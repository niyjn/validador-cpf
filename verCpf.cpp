#include <cctype>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
#include <winnls.h>

using namespace std;

vector<int> token(const string& str) {
    vector<int> numeros;
    for(auto a : str) {
        if (isdigit(a)) {
            numeros.push_back(a - '0');
        }
     } 
   return numeros;
}

bool VerCpf(const string& str) {

    vector<int> digitos = token(str);

    if(digitos.size() != 11) {
        cerr << "Número invalido inserido.\n";
        return false;
    }

    int soma1 = 0;
    for (int i = 0; i < 9; ++i) {
        soma1 += digitos[i] * (10 - i);
    }

    int digito1 = (soma1 % 11 < 2) ? 0 : 11 - (soma1 % 11);

    if (digito1 != digitos[9]) {
        return false;
    }

    int soma2 = 0;
    for (int i = 0; i < 10; ++i) {
        soma2 += digitos[i] * (11 - i);
    }
    int digito2 = (soma2 % 11 < 2) ? 0 : 11 - (soma2 % 11);

    return digito2 == digitos[10];

}

void limparTela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main() {

    SetConsoleOutputCP(CP_UTF8);
    
    cout << "||||||||||||||||||||||||||||||||||||||||||||||||||\n" ;
    cout << "||||||||||||||||||VALIDADOR DE CPF||||||||||||||||\n" ;
    cout << "||||||||||||||||||||||||||||||||||||||||||||||||||\n" ;

    cout << "\nAperte qualquer botão para continuar\n" ;

    string entrada;

    getline(cin, entrada);

    limparTela();

    cout << "Digite seu CPF: \n";

    cin.clear();    

    getline(cin, entrada);

    if(VerCpf(entrada)) {
        cout << "O cpf digitado é válido.\n" ;
    } else {
        cout << "O cpf digitado é inválido.\n";
    }
}