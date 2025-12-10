/* Ficheiro: src/adc_task.c */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/logging/log.h>

#include "config.h"
#include "rtdb.h"
#include "tasks.h"

LOG_MODULE_REGISTER(adc_task, LOG_LEVEL_INF);

/* * Correção: Vamos buscar o nó 'zephyr,user' definido no overlay.
 * Lá dentro está a propriedade 'io-channels = <&adc 2>;'
 */
static const struct adc_dt_spec thermistor_adc = ADC_DT_SPEC_GET_BY_IDX(DT_PATH(zephyr_user), 0);

/* Variáveis locais */
static int16_t sample_buffer;
static float temp_filtered_c = 25.0f;
static bool  filter_inited   = false;

/* Configuração do ADC */
static int adc_setup(void)
{
    if (!adc_is_ready_dt(&thermistor_adc)) {
        LOG_ERR("ADC device not ready");
        return -ENODEV;
    }

    /* Configura o canal automaticamente com base no overlay */
    int ret = adc_channel_setup_dt(&thermistor_adc);
    if (ret < 0) {
        LOG_ERR("adc_channel_setup_dt failed: %d", ret);
        return ret;
    }

    LOG_INF("ADC configurado no canal %d", thermistor_adc.channel_id);
    return 0;
}

/* Leitura em milivolts */
static int adc_read_millivolts(int32_t *mv_out)
{
    int ret;
    struct adc_sequence sequence = {
        .buffer      = &sample_buffer,
        .buffer_size = sizeof(sample_buffer),
        /* Resolução vem do overlay (12 bits) */
        .resolution  = thermistor_adc.resolution,
        /* Canal vem do overlay */
        .channels    = BIT(thermistor_adc.channel_id),
    };

    /* Inicializa sequência (opcional se preenchemos manualmente acima, mas boa prática) */
    adc_sequence_init_dt(&thermistor_adc, &sequence);

    ret = adc_read(thermistor_adc.dev, &sequence);
    if (ret < 0) {
        return ret;
    }

    /* Converte Raw -> mV usando VRef e Ganho do overlay */
    int32_t mv = sample_buffer;
    ret = adc_raw_to_millivolts_dt(&thermistor_adc, &mv);
    if (ret < 0) {
        return ret;
    }

    *mv_out = mv;
    return 0;
}

/* Thread Principal do ADC */
void adc_thread(void *p1, void *p2, void *p3)
{
    ARG_UNUSED(p1);
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    if (adc_setup() < 0) {
        LOG_ERR("Abortando adc_thread devido a erro de setup.");
        return;
    }

    while (1) {
        int32_t mv = 0;

        /* Tenta ler */
        int ret = adc_read_millivolts(&mv);
        
        if (ret == 0) {
            /* Conversão MCP9700: T = (Vout_mV - 500) / 10 */
            float temp_c = (mv - MCP9700_V_OFFSET_MV) / (float)MCP9700_TC_MV_PER_C;

            /* Filtro Exponencial */
            if (!filter_inited) {
                temp_filtered_c = temp_c;
                filter_inited = true;
            } else {
                temp_filtered_c = (FILTER_ALPHA * temp_c) + 
                                  ((1.0f - FILTER_ALPHA) * temp_filtered_c);
            }

            /* Atualizar a Base de Dados (RTDB) */
            rtdb_update_temp((int)temp_filtered_c); // Guarda como int na RTDB
            
            /* (Opcional) Guardar também em float se a RTDB suportar, 
               mas o teu rtdb.c tem rtdb_update_temp(int) */
            
            LOG_DBG("ADC: %d mV | Temp: %.1f C", mv, (double)temp_c);
        } else {
            LOG_ERR("Falha leitura ADC: %d", ret);
        }

        k_msleep(PER_ADC_MS);
    }
}