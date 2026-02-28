#include "sist_refrigeracao.h"
#include <iostream>

int main(){

    //Objeto de Temperatura
    Temperatura estufa;

    std::cout << "SIMULAR SENSOR" << std::endl;
    std::cout << "ADICIONE A TEMPERATURA 10 VEZES (MENOS DE 10 DA ERRO) " << std::endl;

    //Monitoramento
    Monitoramento monitor(estufa);

    //Cria ventilaçao
    Ventilacao vent(estufa);

    //Enviar Dados
    EnviarDados envio;

    for(int i = 0; i < 10; i++){
        float temp;
        std::cout << "Digite a temperatura " << (i+1) << ": ";
        std::cin >> temp;

        estufa.adiciona_temp(temp);

        // Atualiza monitoramento conforme a simulacao ocorre
        monitor.verif_temp();
        float media = monitor.media_temp();
        std::cout << "Media das ultimas 10 contagens: " << media << std::endl;

        // Atualiza ventilação conforme a simulacao ocorre
        vent.coordenar_vent();
        std::cout << "Status da ventilacao: " << (vent.get_status() ? "Ligada" : "Desligada") << std::endl;

        // Envia dados simulando IoT
        envio.enviar_os_dados(&estufa, &media);
        envio.confirmacao_envio();

        std::cout << "-----------------------------\n";
    }

    std::cout << "Simulacao concluida.\n";

    return 0;

}