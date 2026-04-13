/***************************************
* Nombre del curso: Estructura de datos.
* Autor: Abdiel Gonzlez Gomez . 
* Arboles Tree
***************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALFABETO 26

struct TrieNodo {
    struct TrieNodo* hijos[ALFABETO];
    int esFinDePalabra;
};

// Prototipos de funciones
struct TrieNodo* nuevoNodoTrie();
void insertar(struct TrieNodo* raiz, char* palabra);
int buscar(struct TrieNodo* raiz, char* palabra);
int tieneHijos(struct TrieNodo* nodo);
int eliminar(struct TrieNodo* nodo, char* palabra, int nivel, int longitud,int *eli);
void imprimirPalabras(struct TrieNodo* nodo, char* palabra, int nivel);
int Vacio(struct TrieNodo* raiz);

// Funci�n principal para probar el �rbol Trie
int main() {
    struct TrieNodo* raiz = nuevoNodoTrie();
    int opcion,eli;
    char palabra[100];
    
    do {
        system("cls");
        printf("\n                                                                                                                     AG");
        printf("\n\n*************************************************** MENU PRINCIPAL*****************************************************");
        printf("\n\n1. Insertar una palabra");
        printf("\n\n2. Eliminar una palabra");
        printf("\n\n3. Imprimir todas las palabras");
        printf("\n\n4. Salir"); 
        printf("\n***********************************************************************************************************************");
        do {
            printf("\n\n\t\t Elige una opcion del menu: ");
            scanf("%d", &opcion);
        } while(opcion < 1 || opcion > 4); // Se utiliza el ciclo anidado para validar la opci�n correcta del men�
        
        switch (opcion) {
            case 1:
                system("cls");
                 printf("\n                                                                                                                     AG");
                printf("\n\nIngrese la palabra a insertar (solo letras): ");
                scanf("%s", palabra);
                insertar(raiz, palabra);
                printf("\n\n\n\n\n\nPalabra insertada correctamente........................\n");
                getchar();
                printf("presione enter para regresar al menu..............................................................................\n");
                getchar();
                break;
            case 2:
            	eli=0;
                system("cls");
                 printf("\n                                                                                                                     AG");
                if (Vacio(raiz)) {
                    printf("\n\nNo se encontaron datos, arbol vacio.\n\n\n\n\n\n\n");
                } else {
				printf("\n\nIngrese la palabra a eliminar: ");
                scanf("%s", palabra);
                (eliminar(raiz, palabra, 0, strlen(palabra),&eli));
                if(eli){
                    printf("\n\n\n\n\n\nPalabra eliminada correctamente......................\n");
                } else {
                    printf("\n\n\n\n\n\nLa palabra no se encuentra en el arbol..........\n");
                }}
                getchar();
                printf("presione enter para regresar al menu..............................................................................\n");
                getchar();
                break;
            case 3: system("cls");
            	 printf("\n                                                                                                                     AG");
                if (Vacio(raiz)) {
                    printf("\n\nNo se encontraron datos, arbol vacio.\n\n\n\n\n\n");
                } else {
				printf("\n\nPalabras en el Arbol:\n");
                imprimirPalabras(raiz, palabra, 0);
                printf("\n\n\n\n\n\n");
				}
                getchar();
                printf("presione enter para regresar al menu..............................................................................\n");
                getchar();
                break;
            case 4:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opcion no valida. Intente de nuevo.\n");
        }
    } while (opcion != 4);

    return 0;
}

struct TrieNodo* nuevoNodoTrie() {
    int i;
    struct TrieNodo* nodo = (struct TrieNodo*)malloc(sizeof(struct TrieNodo));
    nodo->esFinDePalabra = 0;
    for (i = 0; i < ALFABETO; i++) {
        nodo->hijos[i] = NULL;
    }
    return nodo;
}

void insertar(struct TrieNodo* raiz, char* palabra) {
    int nivel;
    struct TrieNodo* nodo = raiz;
    int longitud = strlen(palabra);
    for (nivel = 0; nivel < longitud; nivel++) {
        int indice = palabra[nivel] - 'a';
        if (!nodo->hijos[indice]) {
            nodo->hijos[indice] = nuevoNodoTrie();
        }
        nodo = nodo->hijos[indice];
    }
    nodo->esFinDePalabra = 1;
}

int buscar(struct TrieNodo* raiz, char* palabra) {
    struct TrieNodo* nodo = raiz;
    int longitud = strlen(palabra), nivel;
    for (nivel = 0; nivel < longitud; nivel++) {
        int indice = palabra[nivel] - 'a';
        if (!nodo->hijos[indice]) {
            return 0;
        }
        nodo = nodo->hijos[indice];
    }
    return (nodo != NULL && nodo->esFinDePalabra);
}

int tieneHijos(struct TrieNodo* nodo) {
    int i;
    for (i = 0; i < ALFABETO; i++) {
        if (nodo->hijos[i]) {
            return 1;
        }
    }
    return 0;
}

int eliminar(struct TrieNodo* nodo, char* palabra, int nivel, int longitud,int *eli) {
	int indice = palabra[nivel] - 'a';
    if (nodo == NULL) {
        return 0;
    }
    // Si llegamos al final de la palabra
    if (nivel == longitud) {
        // Este nodo ya no es el final de la palabra
        if (nodo->esFinDePalabra) {
            nodo->esFinDePalabra = 0;
            *eli=1;
        }

        // Si el nodo no tiene hijos, se puede eliminar
        if (!tieneHijos(nodo)) {
            free(nodo);
            *eli=1;
            return 1;
        }

        return 0;
    }

    if (eliminar(nodo->hijos[indice], palabra, nivel + 1, longitud,eli)) {
        nodo->hijos[indice] = NULL;
        *eli=1;
        // Verificar si el nodo actual no tiene mas hijos y no es el fin de otra palabra
        return (!nodo->esFinDePalabra && !tieneHijos(nodo));
    }

    return 0;
}

void imprimirPalabras(struct TrieNodo* nodo, char* palabra, int nivel) {
    int i,vacio;
    if (nodo->esFinDePalabra) {
        palabra[nivel] = '\0';
        printf("%s\n", palabra);
    }
    for (i = 0; i < ALFABETO; i++) {
        if (nodo->hijos[i]) {
            palabra[nivel] = i + 'a';
            imprimirPalabras(nodo->hijos[i], palabra, nivel + 1);
        }else{
        	vacio=1;
		}
    }
}

int Vacio(struct TrieNodo* raiz) {
    int i;
    for (i = 0; i < ALFABETO; i++) {
        if (raiz->hijos[i] != NULL) {
            return 0;
        }
    }
    return 1;
}

