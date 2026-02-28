//SISTEMA DE REFRIGERAÇÃO DE ESTUFA/PROTÓTIPAGEM CLASSES E MÉTODOS
#ifndef REFRIGERACAO_HPP
#define REFRIGERACAO_HPP

class Temperatura{ //Verifica a temperatura
	private:
		const float temp_min; //Temperatura miníma da estufa
		const float temp_max; //Temperatura máxima da estufa
		float temp_atual; //Temperatura atual da estufa
		float historico_temp[10]; //Vetor que armazena o histórico das 10 últimas temperaturas
		
    public:
	
    	//Construtor
    	Temperatura();
    	
    	//Métodos
    	void adiciona_temp(float temp_nova); //temp_nova = "Leitura de Sensor" add temperaturas (Simulando sensor real)  
   		float media_temp() const; //Tira média da temperatura do histórico e não a altera
   		float get_temp_atual() const; //pega a temperatura atual, constante pois não muda
    	void limpar_historico(); //Limpa hitórico de temperatura para reutilização
    	float get_temp_max() const; //pega a temperatura máxima que é privado e permite fazer a leitura do valor sem altera-lo
    	float get_temp_min() const; //pega a temperatura minima assim como feito na máxima
};

class Monitoramento{ //Classe que monitora funcionamento da estufa
	private:
		Temperatura &temp_ref; //Referência a classe temperatura que obtem a média tirada do histórico
	
	
	public:
		//Construtor
		Monitoramento(Temperatura &t); //Depende de temperatura para objeto ser feito
		
		//Métodos
		void verif_temp()const; //verifica se a temperatura passou da recomendada
		float media_temp() const; //Retorna para o usuário a média da temperatura
		
};


class Ventilacao{ //"Refrigera" se a temperatura passar do limite
	private:
		bool status_vent; //Define o status da ventilação entre true=ligado e false=desligado
		Temperatura &temp_ref; //Referência a temperatura
		
    public:
    	//Construtor
    	Ventilacao(Temperatura &t); //Referência a classe Temperatura
    	
    	//Métodos: 
    	void coordenar_vent(); //liga/desliga de acordo com a temperatura
    	bool get_status() const; //É constante pois status não muda quando recebido
};

class EnviarDados{ //Enviar dados, simulando uma IoT
	private:
		const Temperatura *temp_ptr; //ponteiro para temperatura (Não precisa de "nullptr" pois já aponta para uma variável)
		const float *media_ptr; //ponteiro para média das temperaturas 
		
    public:
    	//Construtor
    	EnviarDados();
    	
    	//Métodos
    	void enviar_os_dados(const Temperatura* t, const float* media);
    	void confirmacao_envio() const;
};

#endif


