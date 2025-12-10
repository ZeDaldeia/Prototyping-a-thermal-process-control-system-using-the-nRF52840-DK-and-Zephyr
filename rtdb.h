// Define a estrutura SystemState e as funções para ler e escrever o estado global partilhado entre tasks, 
// de forma segura a usar mutex.

#ifndef RTDB_H
#define RTDB_H

#include <stdbool.h>


// Estrutura que contém o estado global do sistema
typedef struct SystemState {
    float current_temp;         // Temperatura atual medida pelo sensor
    float setpoint_temp;        // Temperatura alvo definida pelo utilizador
    bool system_on;             // Estado do atuador (aquecedor ligado/desligado)
    int actuation;              // Nível de atuação do PWM (0-100%)
} SystemState;


void rtdb_init(void); // Inicializa a base de dados de tempo real

struct SystemState rtdb_read_all(void); // Lê todo o estado do sistema de forma segura
void rtdb_toggle_system(void);          // Alterna o estado do sistema (ON/OFF)
void rtdb_change_setpoint(int delta);       // Altera o setpoint de temperatura em delta graus
void rtdb_update_temp(int new_temp);    // Atualiza a temperatura atual medida
void rtdb_update_actuation(int new_actuation);  // Atualiza o nível de atuação do aquecedor

#endif // RTDB_H