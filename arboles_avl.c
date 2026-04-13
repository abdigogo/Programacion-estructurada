/***************************************
* Nombre del curso: Estructura de datos.
* Autor: Abdiel Gonzlez Gomez . 
* Arboles AVL
***************************************/
#include <stdio.h>
#include <stdlib.h>

struct Nodo {
    int dato;
    struct Nodo* izquierda;
    struct Nodo* derecha;
    int altura;
};

// Prototipos de funciones
int obtenerAltura(struct Nodo* N);
int maximo(int a, int b);
struct Nodo* nuevoNodo(int llave);
struct Nodo* rotacionDerecha(struct Nodo* np);
struct Nodo* rotacionIzquierda(struct Nodo* np);
int obtenerBalance(struct Nodo* N);
struct Nodo* insertar(struct Nodo* nodo, int num);
struct Nodo* nodoMinimo(struct Nodo* nodo);
struct Nodo* eliminarNodo(struct Nodo* raiz, int num);
void recorridoPreorden(struct Nodo* raiz);
void insertarConjunto(struct Nodo** raiz);

// Funci�n principal para probar el �rbol AVL
int main() {
    struct Nodo* raiz = NULL;
    int opcion, dato;
    
    do {
    	system("cls");
    	printf("\n                                                                                                                     AG");
        printf("\n\n*************************************************** MENU PRINCIPAL*****************************************************");
        printf("\n\n1. Insertar un conjunto de elementos");
        printf("\n\n2. Insertar un elemento");
        printf("\n\n3. Imprimir el arbol en preorden");
        printf("\n\n4. Eliminar un elemento");
        printf("\n\n5. Salir"); 
        printf("\n***********************************************************************************************************************");
        do {
            printf("\n\n\t\t Elige una opcion del menu: ");
            scanf("%d", &opcion);
        } while(opcion < 1 || opcion > 5); // Se utiliza el ciclo anidado para validar la opci�n correcta del men�
        
        switch(opcion) {
            case 1:
            	system("cls");
                insertarConjunto(&raiz);
                getchar();
                printf("\nprecione enter para regresar al menu..............................................................................\n");
                getchar();
                break;
            case 2:
            	system("cls");
                printf("\nIngrese el elemento a insertar: ");
                scanf("%d", &dato);
                raiz = insertar(raiz, dato);
                getchar();
                printf("\nprecione enter para regresar al menu..............................................................................\n");
                getchar();
                break; 
            case 3:
            	system("cls");
                printf("\nRecorrido en preorden del arbol AVL: ");
                if(raiz!=NULL){
                recorridoPreorden(raiz);
                }else{
                	printf("\nNo se encontraron datos, arbol bacio............................................");
				}
                getchar();
                printf("\nprecione enter para regresar al menu.............................................................................\n");
                getchar();
                break;
            case 4:
            	system("cls");
                printf("Ingrese el elemento a eliminar: ");
                scanf("%d", &dato);
                raiz = eliminarNodo(raiz, dato);
                getchar();
                printf("\nprecione enter para regresar al menu................................................................................\n");
                getchar();
                break;
            case 5:
                printf("Saliendo...\n");
                break;
        }
    } while(opcion != 5); // El ciclo termina cuando el usuario ingresa la opci�n 5
    return 0;
}

int obtenerAltura(struct Nodo* N) {
    if (N == NULL)
        return 0;
    return N->altura;
}

int maximo(int a, int b) {
    return (a > b) ? a : b;
}

struct Nodo* nuevoNodo(int num) {
    struct Nodo* nodo = (struct Nodo*)malloc(sizeof(struct Nodo));
    if(nodo == NULL) {
        printf("\nMemoria llena");
        return NULL;
    } else {
        nodo->dato = num;
        nodo->izquierda = NULL;
        nodo->derecha = NULL;
        nodo->altura = 1; 
        printf("El numero %d fue ingresado correctamente........................................", num);
        return nodo;
    }
}

struct Nodo* rotacionDerecha(struct Nodo* np) {
    struct Nodo* hinp = np->izquierda;
    struct Nodo* hdhi = hinp->derecha;

    hinp->derecha = np;
    np->izquierda = hdhi;

    np->altura = maximo(obtenerAltura(np->izquierda), obtenerAltura(np->derecha)) + 1;
    hinp->altura = maximo(obtenerAltura(hinp->izquierda), obtenerAltura(hinp->derecha)) + 1;

    return hinp;
}

struct Nodo* rotacionIzquierda(struct Nodo* np) {
    struct Nodo* hdnp = np->derecha;
    struct Nodo* hihd = hdnp->izquierda;

    hdnp->izquierda = np;
    np->derecha = hihd;

    np->altura = maximo(obtenerAltura(np->izquierda), obtenerAltura(np->derecha)) + 1;
    hdnp->altura = maximo(obtenerAltura(hdnp->izquierda), obtenerAltura(hdnp->derecha)) + 1;

    return hdnp;
}

int obtenerBalance(struct Nodo* N) {
    if (N == NULL)
        return 0;
    return obtenerAltura(N->izquierda) - obtenerAltura(N->derecha);
}

struct Nodo* insertar(struct Nodo* nodo, int num) {
    if (nodo == NULL)
        return nuevoNodo(num);

    if (num < nodo->dato)
        nodo->izquierda = insertar(nodo->izquierda, num);
    else if (num > nodo->dato)
        nodo->derecha = insertar(nodo->derecha, num);
    else {
        printf("El dato numero %d ya existe en el Arbol...........................................", num);
        return nodo;
    }

    nodo->altura = 1 + maximo(obtenerAltura(nodo->izquierda), obtenerAltura(nodo->derecha));

    int balance = obtenerBalance(nodo);

    // Caso Izquierda-Izquierda
    if (balance > 1 && num < nodo->izquierda->dato)
        return rotacionDerecha(nodo);

    // Caso Derecha-Derecha
    if (balance < -1 && num > nodo->derecha->dato)
        return rotacionIzquierda(nodo);

    // Caso Izquierda-Derecha
    if (balance > 1 && num > nodo->izquierda->dato) {
        nodo->izquierda = rotacionIzquierda(nodo->izquierda);
        return rotacionDerecha(nodo);
    }

    // Caso Derecha-Izquierda
    if (balance < -1 && num < nodo->derecha->dato) {
        nodo->derecha = rotacionDerecha(nodo->derecha);
        return rotacionIzquierda(nodo);
    }

    return nodo;
}

struct Nodo* nodoMinimo(struct Nodo* nodo) {
    struct Nodo* actual = nodo;
    while (actual->izquierda != NULL)
        actual = actual->izquierda;
    return actual;
}

struct Nodo* eliminarNodo(struct Nodo* raiz, int num) {
    if (raiz == NULL){
    	printf("El numero %d no se encontro en el Arbol........................................ ",num);
        return raiz;}

    if (num < raiz->dato)
        raiz->izquierda = eliminarNodo(raiz->izquierda, num);
    else if (num > raiz->dato)
        raiz->derecha = eliminarNodo(raiz->derecha, num);
    else {
        // Nodo con solo un hijo o sin hijos
        if ((raiz->izquierda == NULL) || (raiz->derecha == NULL)) {
            struct Nodo* temp = raiz->izquierda ? raiz->izquierda : raiz->derecha;

            // Nodo sin hijos
            if (temp == NULL) {
                temp = raiz;
                raiz = NULL;
            } else // Nodo con un hijo
                *raiz = *temp; 
            free(temp);
            printf("El numero %d se elimino correctamente............................................",num);
        } else {
            // Nodo con dos hijos: obtener el sucesor 
            struct Nodo* temp = nodoMinimo(raiz->derecha);

            // Copiar los datos del sucesor 
            raiz->dato = temp->dato;

            // Eliminar el sucesor
            raiz->derecha = eliminarNodo(raiz->derecha, temp->dato);
        }
    }

    // Si el �rbol ten�a solo un nodo, devolver
    if (raiz == NULL)
        return raiz;

    // Actualizar la altura del nodo actual
    raiz->altura = maximo(obtenerAltura(raiz->izquierda), obtenerAltura(raiz->derecha)) + 1;

    // Obtener el factor de balance de este nodo para comprobar si se desbalance�
    int balance = obtenerBalance(raiz);

    // Si el nodo se desbalancea, hay 4 casos

    // Caso Izquierda-Izquierda
    if (balance > 1 && obtenerBalance(raiz->izquierda) >= 0)
        return rotacionDerecha(raiz);

    // Caso Izquierda-Derecha
    if (balance > 1 &&

 obtenerBalance(raiz->izquierda) < 0) {
        raiz->izquierda = rotacionIzquierda(raiz->izquierda);
        return rotacionDerecha(raiz);
    }

    // Caso Derecha-Derecha
    if (balance < -1 && obtenerBalance(raiz->derecha) <= 0)
        return rotacionIzquierda(raiz);

    // Caso Derecha-Izquierda
    if (balance < -1 && obtenerBalance(raiz->derecha) > 0) {
        raiz->derecha = rotacionDerecha(raiz->derecha);
        return rotacionIzquierda(raiz);
    }

    return raiz;
}

void recorridoPreorden(struct Nodo* raiz) {
    if (raiz != NULL) {
        printf("%d ", raiz->dato);
        recorridoPreorden(raiz->izquierda);
        recorridoPreorden(raiz->derecha);
		}
}

void insertarConjunto(struct Nodo** raiz) {
    int n, llave, i;
    printf("\nIngrese el numero de elementos a insertar: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("\n\nIngrese el elemento %d: ", i + 1);
        scanf("%d", &llave);
        *raiz = insertar(*raiz, llave);
    }
}
