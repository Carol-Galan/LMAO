#include <stdio.h>
#include <conio.h>
#define CUERPO 250
#include <stdlib.h>

//Definiciones y declaraciones globales
typedef struct tipoNodo{  
    int i;
    int j;
    struct tipoNodo *sig;
}tipoNodo;

typedef struct tipoSerpiente{
    struct tipoNodo* cabeza;
    struct tipoNodo* ultimo;
}tipoSerpiente;

tipoSerpiente S;
tipoNodo* temp;
tipoNodo* siguiente;
int cantCuerpo=0;

char manzana = '*';

//Funciones
void iniciarMapa (char);
void mostrarMapa (char);
void moverse (struct tipoSerpiente S, char mapa [21][23], int mov, int cantCuerpo);
int generarManzana (char**, int);

//------------------------------------------------------------------------------------------------------MAIN
int main (){

    //Variables
    int i, j, k = 0; //Bucles
    char mapa [21][23]; //Matriz del mapa
    char *mapaP; //Puntero a la matriz
    int mov=6; //Movimiento en int
    char entrada; //Movimiento en char
    int posI, posJ; //Coordenadas de la siguiente casilla
    char sigPosChar; //Contenido de la siguiente casilla
    char *posicionesLibres [289]; //Array de punteros a cada casilla del tablero (de mapa) jugable
    tipoNodo nodo;
    int hasPerdido = 0;


    //Iniciaci�n de cosas
    for(i=2; i<19; i++){
    	for(j=3; j<20; j++){
    		posicionesLibres [k] = &mapa[i][j];
            k++;
		}
	}

    S.cabeza = &nodo;
    S.ultimo = &nodo;
    S.cabeza->sig=NULL;

    S.cabeza->i=11;
    S.cabeza->j=6;
    S.ultimo->i=11;
    S.ultimo->j=6;

    //Iniciar mapa
    for (i=0; i<2; i++){
        for (j=0; j<23; j++){
            mapa[i][j] = 'N';
        }
    }

    for (i=2; i<20; i++){
        for(j=0; j<3; j++){
            mapa[i][j] = 'N';
        }
        for(j=20; j<23; j++){
            mapa[i][j] = 'N';
        }
    }

    for(i=19; i<21; i++){
        for(j=0; j<23; j++){
            mapa[i][j] = 'N';
        }
    }
    
    for(i=2; i<19; i++){
    	for(j=3; j<20; j++){
    		mapa[i][j] = ' ';
		}
	}
	
    mapa[S.cabeza->i][S.cabeza->j] = 'o';
	mapa[11][16] = manzana;
	
	
    //Mostrar mapa
    for(i=0; i<21; i++){
        for(j=0; j<23; j++){
            printf("%c", mapa[i][j]);
        }
        printf("\n");
    }
    
    //Comienzo del juego
    while(hasPerdido == 0){
        //A�adir que se empieze cuando se pulse una tecla
        //A�adir pantalla de inicio y fin
        //Pedir movimiento
        usleep(1);
        entrada = _getch();
        if (entrada == 50 || entrada == 54 || entrada == 52 || entrada == 56){
            mov = entrada-48;    
        }
        printf("%d", mov);

        //Se calcula la siguiente casilla
        posI = S.cabeza->i;
        posJ = S.cabeza->j;

        switch (mov){
        case 8:
            sigPosChar = mapa[posI-1][posJ];
            if(sigPosChar == ' '){
                moverse (S, mapa, mov, cantCuerpo);
            }else if(sigPosChar == manzana){
                moverse (S, mapa, mov, cantCuerpo);
                cantCuerpo = generarManzana (posicionesLibres, cantCuerpo);
            }else{
                //choca (pierde)
            }
            break;
        case 4:
            sigPosChar = mapa[posI][posJ-1];
            if(sigPosChar == ' '){
                moverse (S, mapa, mov, cantCuerpo);            
            }else if(sigPosChar == manzana){
                moverse (S, mapa, mov, cantCuerpo);
                cantCuerpo = generarManzana (posicionesLibres, cantCuerpo);
            }else{
                //choca (pierde)
            }
            break;
        case 2:
            sigPosChar = mapa[posI+1][posJ];
            if(sigPosChar == ' '){
                moverse (S, mapa, mov, cantCuerpo);
            }else if(sigPosChar == manzana){
                moverse (S, mapa, mov, cantCuerpo);
                cantCuerpo = generarManzana (posicionesLibres, cantCuerpo);
            }else{
                //choca (pierde)
            }
            break;
        case 6:
            sigPosChar = mapa[posI][posJ+1];
            if(sigPosChar == ' '){
                moverse (S, mapa, mov, cantCuerpo);
            }else if(sigPosChar == manzana){
                moverse (S, mapa, mov, cantCuerpo);
                cantCuerpo = generarManzana (posicionesLibres, cantCuerpo);
            }else{
                //choca (pierde)
            }
            break;
        default:
            moverse (S, mapa, mov, cantCuerpo);
            break;
        }   

        //Mostrar mapa
        for(i=0; i<21; i++){
            for(j=0; j<23; j++){
                printf("%c", mapa[i][j]);
            }
            printf("\n");
        }


    }

	

    return 0;
}

//Generar manzana
int generarManzana (char **pL, int cantCuerpo){
    int i, j;
    j=(rand() % 289);
    for (i=0; i<10; i++){
        if(*pL[j]==' '){
            *pL[j]=manzana;
            cantCuerpo++;
            return cantCuerpo;
        }
    }
    for (i=0; i<289; i++){
        if(*pL[i]==' '){
            *pL[i]=manzana;
            cantCuerpo++;
            return cantCuerpo;
        }
    }
    cantCuerpo++;
    //ha ganado
    return;
}
//Moverse
void moverse (struct tipoSerpiente S, char mapa [21][23], int mov, int cantCuerpo){
    if (cantCuerpo==0){
        switch (mov){
        case 8:
            mapa[S.cabeza->i][S.cabeza->j]=' ';
            mapa[S.cabeza->i-1][S.cabeza->j]='o';
            S.cabeza->i--;
            break;
        case 6:
            mapa[S.cabeza->i][S.cabeza->j]=' ';
            mapa[S.cabeza->i][S.cabeza->j+1]='o';
            S.cabeza->j++;
            break;
        case 4:
            mapa[S.cabeza->i][S.cabeza->j]=' ';
            mapa[S.cabeza->i][S.cabeza->j-1]='o';
            S.cabeza->j--;
            break;
        case 2:
            mapa[S.cabeza->i][S.cabeza->j]=' ';
            mapa[S.cabeza->i+1][S.cabeza->j]='o';
            S.cabeza->i++;
            break;
        default:
        //error
            break;
        }
    }else{
        mapa[S.ultimo->i][S.ultimo->j]=' ';
        temp=S.ultimo;
        siguiente=S.ultimo->sig;
        while(siguiente!=NULL){
            temp->i=siguiente->i;
            temp->j=siguiente->j;
            temp=siguiente;
            siguiente=siguiente->sig;
        }
        mapa[temp->i][temp->j]=(char)CUERPO;
        switch(mov){
            case 8:
                temp->i--;
                mapa[temp->i][temp->j]='o';
                break;
            case 6:
                temp->j++;
                mapa[temp->i][temp->j]='o';
                break;
            case 4:
                temp->j--;
                mapa[temp->i][temp->j]='o';
                break;
            case 2:
                temp->i++;
                mapa[temp->i][temp->j]='o';
                break;
            default:
            //error
                break;
        }
    }
    return;
}



/*
void iniciarMapa (char mapa){
	int i, j;
    for (i=0; i<2; i++){
        for (j=0; j<23; j++){
            mapa[i][j] = 'N';
        }
    }

    for (i=2; i<20; i++){
        for(j=0; j<3; j++){
            mapa[i][j] = 'N';
        }
        for(j=20; j<23; j++){
            mapa[i][j] = 'N';
        }
    }

    for(i=19; i<21; i++){
        for(j=0; j<23; j++){
            mapa[i][j] = 'N';
        }
    }
}

void mostrarMapa (char mapa){
	int i, j;
    for(i=0; i<21; i++){
        for(j=0; j<23; j++){
            printf("%c", mapa[i][j]);
        }
        printf("\n");
    }
}
*/


//Pedir entrada sin pulsar enter
/*

#include <conio.h> // Para _kbhit() y _getch()
#include <stdio.h>

int main() {
    char ch;
    while (!_kbhit()) { // Espera a que se presione una tecla
        // Puedes hacer otras cosas aqu� mientras no se presiona nada
    }
        //vamos a sustituir el while por sleep(<segundos>)
    ch = _getch(); // Lee el car�cter sin esperar Enter
    printf("\nHas presionado: %c\n", ch);
    return 0;
}
*/

