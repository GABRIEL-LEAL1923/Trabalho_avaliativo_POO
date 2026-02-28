//SISTEMA DE REFRIGERAÇÃO DE ESTUFA/IMPLEMENTAÇÃO CLASSES/CONSTRUTORES E MÉTODOS
#include "sist_refrigeracao.h"
#include <iostream>

//CLASSE Temperatura
//CONSTRUTOR
Temperatura::Temperatura() :
 temp_min(28.5f), temp_max(37.5f), temp_atual(28.5f){ //Inicia as constantes de min, max, valor atual

  // Inicializa o histórico com 10 valores iguais a temp_min
    for(int i = 0; i < 10; i++)
        historico_temp[i] = temp_min;
}
//Adiciona temperatura simulando sensor
void Temperatura::adiciona_temp(float temp_nova){
	temp_atual = temp_nova; //Inicia com temperatura atual igual a nova adicionada ou inicializada
	
	for(int i = 0; i < 9; i++){
		historico_temp[i] = historico_temp[i+1];
	}
		historico_temp[9] = temp_nova;
}

//Tira a média das temperaturas armazenadas no array (histórico)
float Temperatura::media_temp() const{
	float soma = 0.0f;
	for(int i = 0; i < 10; i++){
		soma += historico_temp[i];
	}
	return soma/10.0f;
}

//Retorna temperatura atual lendo-a
float Temperatura::get_temp_atual() const{
	return temp_atual;
}

//Retorna temperatura máxima lendo-a,
float Temperatura::get_temp_max()const{
	return temp_max; 
}

//Retorna temperatura miníma lendo-a
float Temperatura::get_temp_min() const{
	return temp_min;
}

//Limpa histórico ao final, função interna não imprime nada
void Temperatura::limpar_historico(){
    for (int i = 0; i < 10; i++)
        historico_temp[i] = temp_min;

    temp_atual = temp_min;
}

//CLASSE Ventilacao
//CONSTRUTOR

Ventilacao::Ventilacao(Temperatura &t) : temp_ref(t){ //Inicializa a referência de Temperatura
	status_vent = false; 
	
	coordenar_vent();
}

void Ventilacao::coordenar_vent(){
	if(temp_ref.get_temp_atual() > temp_ref.get_temp_max()){
		status_vent = true; 
	}
	else{
		status_vent = false;
	}
}

bool Ventilacao::get_status() const{
	return status_vent;
}

//CLASSE Monitoramento
//CONSTRUTOR
Monitoramento::Monitoramento(Temperatura &t) : temp_ref(t){
	
}

//Mostra a temperatura e o intervalo recomendado
void Monitoramento::verif_temp() const{
	float atual = temp_ref.get_temp_atual();
	
    std::cout << "__________ATENCAO!____________\n" << std::endl;
	std::cout << "TEMPERATURA ATUAL: \n" << atual << std::endl;
	
	if(atual < temp_ref.get_temp_min()){
    	std::cout << "Atencao: temperatura abaixo do recomendado!\n" << std::endl;
	}
	else if(atual > temp_ref.get_temp_max()){
		std::cout << "Atencao: temperatura acima do recomendado!\n" << std::endl;
	}
	else{
	std::cout << "temperatura dentro do intervalo recomendado\n" << std::endl;
	}
}

//Retorna a média da temperatura do histórico
float Monitoramento::media_temp() const{
	return temp_ref.media_temp();
}

//CLASSE EnviarDados
//CONSTRUTOR
EnviarDados::EnviarDados() : temp_ptr(NULL), media_ptr(NULL) //Inicia ponteiros como nulo
{
	
}

//Enviar dados
void EnviarDados::enviar_os_dados(const Temperatura* t, const float* media){
	temp_ptr = t;
	media_ptr = media;
	
	std::cout << "Enviando dados...\n";
    std::cout << "Temperatura atual: " << temp_ptr->get_temp_atual() << std::endl;
    std::cout << "Media das ultimas leituras: " << *media_ptr << std::endl;
}

//Confirmação do envio
void EnviarDados::confirmacao_envio() const {
    std::cout << "Dados enviados com sucesso!" << std::endl;
}




























