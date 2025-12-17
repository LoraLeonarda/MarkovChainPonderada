#include <iostream>
#include <fstream>
#include <random>
#include <cctype>
using namespace std;

typedef uint64_t bint;

class geradormc
{
	private:
		vector<string> Texto;
		string FormatarToken(string Token);
		string ProximaPalavra(vector<string> Ultimas);
		
	public:
		void DefinirTexto(string Filename);
		vector<string> GerarTexto(int Kernel, int Tamanho);
};

// Formata token se necessário (como remover pontos e letras maiusculas)
string geradormc::FormatarToken(string Token)
{
	for(char& c : Token)
	{
		c = tolower(c);
	}
	
	if(Token.size() > 1)
	{
		if(Token.at(Token.size()-1) < 'a' || Token.at(Token.size()-1) > 'z')
		{
			Token = Token.substr(0, Token.size()-1);
		}
		
		if(Token.at(0) < 'a' || Token.at(0) > 'z')
		{
			Token = Token.substr(1);
		}
	}
	
	return Token;
}

// Define o texto usado de base
void geradormc::DefinirTexto(string Filename)
{
	fstream Arq(Filename);
	string Lido;
	while(Arq >> Lido){Texto.push_back(FormatarToken(Lido));}
}

// Retorna uma próxima palavra aleatória
string geradormc::ProximaPalavra(vector<string> Ultimas)
{
	// Variaveis pro processo
	int KernelSize = Ultimas.size();
	vector<string> Opcoes;
	bool Match = true;
	
	// O pior loop da minha vida
	for(bint i=KernelSize+1 ; i<Texto.size()-KernelSize ; i++)
	{
		// Testar se da match
		Match = true;
		for(int j=1 ; j<=KernelSize ; j++)
		{
			// Para cada palavra das opções, checar todas as do texto original, se diferente, sem match
			if(Ultimas[KernelSize-j] != Texto[i-j]){Match = false;}
		}
		
		// Se der match, adicionar como uma opção valida
		if(Match){Opcoes.push_back(Texto[i]);}
	}
	
	// DEBUG
	/*
	cout << "\nPara as palavras { ";
	for(string i : Ultimas){cout << i << " - ";}
	cout << "}, Temos as opções:\n{ ";
	for(string i : Opcoes){cout << i << " - ";}
	cout << "}" << endl;
	*/
	
	//if(Opcoes.size() > 1){cout << "TEMOS OPÇÕES" << endl;}
	
	// Retorna opção aleatória
	int Escolha = rand()%Opcoes.size();
	return Opcoes[Escolha];
}

// Gera texto, é só isso mesmo
vector<string> geradormc::GerarTexto(int Kernel, int Tamanho)
{
	// Variaveis para a execução
	vector<string> Gerado;
	bint Util;
	
	// Inicializar o texto gerador com uma sequencia de palavras do texto original
	Util = rand()%Texto.size();
	if(Util <= Kernel){Util += Kernel;}
	if(Util >= Texto.size()-Kernel){Util -= Kernel;}
	for(int i=0 ; i<Kernel ; i++)
	{
		Gerado.push_back(Texto[Util+i]);
	}
	
	// Gerar ihullll
	for(int i=0 ; i<Tamanho ; i++)
	{
		// Obter ultimas palavras
		vector<string> Ultimas;
		for(int j=Kernel-1 ; j>=0 ; j--)
		{
			Ultimas.push_back(Gerado[Gerado.size()-j-1]);
		}
		
		// RUN
		Gerado.push_back(ProximaPalavra(Ultimas));
	}
	
	// FOI
	return Gerado;
}






int main(int argc, char *argv[])
{
	srand(time(NULL));
	
	geradormc Gen;
	Gen.DefinirTexto(argv[1]);
	vector<string> Gerado;
	Gerado = Gen.GerarTexto(stoi(argv[2]), 32);
	
	int Quebra = 0;
	for(string i : Gerado)
	{
		Quebra += 1;
		cout << i << " ";
		if(Quebra >= 8)
		{
			cout << endl;
			Quebra = 0;
		}
	}
	cout << endl;
}