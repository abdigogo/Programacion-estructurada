/***************************************
* Nombre del curso: Estructura de datos.
* Autor: Abdiel Gonzlez Gomez . 
* Arboles binarios
***************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define NOM 50


typedef struct arbol{
    int dato;
    struct arbol *p;
    struct arbol *izq;
    struct arbol *der;    
}tipoArbol;


typedef tipoArbol *tipoArbolPtr;

//prototipos de las funciones
void insertar(tipoArbolPtr *raizT, int dato);
void leerArchivo(tipoArbolPtr *raizT, char arch[]);
void eliminar(tipoArbolPtr *raizT, int dato);
tipoArbolPtr buscar(tipoArbolPtr raizT, int dato);
void postOrden(tipoArbolPtr raizT);
void preOrden(tipoArbolPtr raizT);
void enOrden(tipoArbolPtr raizT);
void modificar(tipoArbolPtr *raizT, int dato, int datoNuevo);
void minimo(tipoArbolPtr raizT);
void maximo(tipoArbolPtr raizT);
void predecesor(tipoArbolPtr raizT, int num);
void sucesor(tipoArbolPtr raizT, int num);
void guardar(tipoArbolPtr raizT, char nom[]);
void guardarPreorden(tipoArbolPtr raizT,FILE *archivo);

int main(){
    tipoArbolPtr raiz=NULL;
    int opcion, num, opreco,mod,dnw;
    char buffer[NOM], nombre[NOM],son[2]; 
	do {
		system("cls");
		printf("\n                                                                                                                     AG");
		printf("\n\n*************************************************** MENU PRINCIPAL*****************************************************");
		printf("\n\n1.- Insertar un elemento.");
		printf("\n\n2.- Insertar elementos de un archivo de texto.");
		printf("\n\n3.- Eliminar un elemento.");
		printf("\n\n4.- Buscar un elemento.");
		printf("\n\n5.- Recorrer el arbol.");
		printf("\n\n6.- Modificar un elemento.");
		printf("\n\n7.- Encontrar el minimo.");
		printf("\n\n8.- Encontrar el maximo.");
		printf("\n\n9.- Encontrar el predecesor. (antecesor).");
		printf("\n\n10.- Encontrar el sucesor.");
		printf("\n\n11.- Guardar datos al archivo.");
		printf("\n\n12.- Salir");
		printf("\n***********************************************************************************************************************");
		do {
			printf("\n\n\t\t Elige una opcion del menu: ");
			scanf("%d", &opcion);
		} while(opcion<1 || opcion>12); // Se utiliza el ciclo anidado para la validar la opci�n correcta del men�
		
			switch(opcion) { // Se aplica o calcula la operaci�n seleccionada
			case 1: system("cls");
				 printf("\nQue numero deseas agregar: ");
			        scanf("%d",&num);
			        insertar(&raiz,num);
			        getchar();
                    printf("\nprecione enter para regresar al menu..............................................................................\n");
                    getchar();
			break;
			case 2: system("cls");
			        printf("\nIngresas el nombre del archivo solo archivos de extencion .txt\n");
			        getchar();
                    fgets(nombre,NOM,stdin);
                    nombre[strlen(nombre)-1]=0;
                    strcat( nombre,".txt");
                    leerArchivo(&raiz,nombre);
                    printf("\nprecione enter para regresar al menu..............................................................................\n");
                    getchar();
			break;
			case 3:system("cls");
			       printf("\nIngresa el dato a eliminar: ");
                    scanf("%d",&num);
                    eliminar(&raiz,num);
                    getchar();
                    printf("\nprecione enter para regresar al menu..............................................................................\n");
                    getchar();
			break;
			case 4: system("cls");
			        printf("\nIngresa el numero que desea buscar:");
                    scanf("%d",&num);
                    if(buscar(raiz,num)!=NULL){
                    printf("\nDato encontrado");	
					}else{
						printf("\nDato no encontardo");
					}
					getchar();
                    printf("\nprecione enter para regresar al menu..............................................................................\n");
                    getchar();
			break;
			case 5: system("cls");
			        printf("\n1. Orden  \n2. Preorden  \n3.Postorden\n");
                    printf("Como desea recorrer el arbol? ");
                    scanf("%d",&opreco);
                     switch (opreco){
            case 1: 
                printf("\nRecorrido en orden:");
                if(raiz==NULL){
                	printf("\nNo se encontraron datos, arbol bacio...................................................");
				}else{
                enOrden(raiz);}
                getchar();
                printf("\nprecione enter para regresar al menu..............................................................................\n");
                getchar();
                
                break;
            case 2:
            	printf("\nRecorrido en Preorden:");
                if(raiz==NULL){
                	printf("\nNo se encontraron datos, arbol bacio...................................................");
				}else{
                preOrden(raiz);}
                getchar();
                printf("\nprecione enter para regresar al menu..............................................................................\n");
                getchar();
                break;
            case 3:
            	printf("\nRecorrido en Postorden:");
                if(raiz==NULL){
                printf("\nNo se encontraron datos, arbol bacio...................................................");
				}else{
                postOrden(raiz);}
                getchar();
                printf("\nprecione enter para regresar al menu..............................................................................\n");
                getchar();
                break;
            default:
                break;
            }
            break;
			case 6: system("cls");
			        printf("\nIngresa el numero que desea modificar: ");
			        scanf("%d",&mod);
                    printf("\nIngresa el numero por el que lo desae modificar: ");
                    scanf("%d",&dnw);
                    modificar(&raiz, mod,dnw);
                     getchar();
                printf("\nprecione enter para regresar al menu..............................................................................\n");
                getchar();
			break;
			case 7: system("cls");
			        minimo(raiz);
			        getchar();
                    printf("\nprecione enter para regresar al menu..............................................................................\n");
                    getchar();
			break;
			case 8: system("cls");
			        maximo(raiz);
			        getchar();
                    printf("\nprecione enter para regresar al menu..............................................................................\n");
                    getchar();
			break;
			case 9: system("cls");
			        printf("Ingresa el numero del cual deseas saber el predecesor:");
                    scanf("%d",&num);
                    predecesor(raiz,num);
                    getchar();
                    printf("\nprecione enter para regresar al menu..............................................................................\n");
                    getchar();
			break;
			case 10: system("cls");
			         printf("Ingresa el numero del cual deseas saber el sucesor:");
                     scanf("%d",&num);
                     sucesor(raiz,num);
                     getchar();
                     printf("\nprecione enter para regresar al menu..............................................................................\n");
                     getchar();
			break;
			case 11:system("cls");
			        printf("\nIngrese el nombre con el cual quiere guardar el archivo ");
			         getchar();
                     fgets(nombre,NOM,stdin);
                     nombre[strlen(nombre)-1]=0;
                     strcat( nombre,".txt");
                     guardar(raiz, nombre);
                     getchar();
                     printf("\nprecione enter para regresar al menu..............................................................................\n");
                     getchar();
			break;
			 case 12:
                printf("Saliendo...\n");
                break;
		}
	} while(opcion!=12); // El ciclo termina cuando el usuario ingresa la opci�n 12
	return 0;
}


void insertar(tipoArbolPtr *raizT, int dato){
    tipoArbolPtr nuevo, anterior, actual;
    nuevo=(tipoArbolPtr)malloc(sizeof(tipoArbol));
    if(nuevo==NULL)
        printf("\nNo hay memoria.");
    else{
        nuevo->dato=dato;
        nuevo->izq=NULL;
        nuevo->der=NULL;
        nuevo->p=NULL;
        if(*raizT==NULL){
            *raizT=nuevo;
            printf("\nSe ingreso correctamente: el %d.",dato);
        }
        else{
            anterior=actual=*raizT;
            while (actual!=NULL && anterior->dato!=dato){
                anterior=actual;
                if(dato< anterior->dato)
                    actual=actual->izq;
                else
                    actual=actual->der;
            }
            if(dato==anterior->dato)
                printf("%d%s\n",dato," Es un duplicado");
            else{
                if (dato<anterior->dato)
                    anterior->izq=nuevo;
                else
                    anterior->der=nuevo;
                nuevo->p=anterior;
                printf("\nSe ingreso correctamente: el %d",dato);
            }   
        }
    }
}

void leerArchivo(tipoArbolPtr *raizT, char Arch[]){
    FILE *arch = NULL;
    int aux;
    char buffer[NOM];
    char *token;

    if ((arch = fopen(Arch, "r")) != NULL) {
        if (fgets(buffer, NOM, arch) != NULL) {
            token = strtok(buffer, ",");
            while (token != NULL) {
                aux = atoi(token);  
                insertar(raizT,aux);  
                token = strtok(NULL, ",");
            }
        }
        fclose(arch); 
    } else {
        printf("\nNo se pudo abrir el archivo");
    }
    return ;
}

void eliminar(tipoArbolPtr *raizT, int dato) {
    tipoArbolPtr act = *raizT, padre = NULL, sucesor, hijo, aux;
    
    if (*raizT == NULL) {
        printf("el arbol esta vacio");
        return ;
    }
   act=buscar(*raizT,dato);
    if (act == NULL) {
        printf("\nNo se encontro el dato");
        
    }else{
        // Caso 1:es una hoja
        if (act->izq == NULL && act->der == NULL) {
            if (padre == NULL)
                *raizT = NULL;
            else if (padre->izq == act)
                padre->izq = NULL;
            else
                padre->der = NULL;
        }
        // Caso 2:tiene un solo hijo
        else if (act->izq == NULL || act->der == NULL) {
            hijo = (act->izq != NULL) ? act->izq : act->der;  
            if (padre == NULL)
                *raizT = hijo;
            else if (padre->izq == act)
                padre->izq = hijo;
            else
                padre->der = hijo;
        }
        // Caso 3:tiene dos hijos
        else {
            sucesor=act->der;
            while (sucesor->izq!=NULL)
                sucesor=sucesor->izq;
            aux=act->izq;
            sucesor->izq=aux;
            if(padre->dato<sucesor->dato)
                padre->der=sucesor;
            else
                padre->izq=sucesor;
        }
    }
    free(act);
    
    return ;
}

tipoArbolPtr buscar(tipoArbolPtr raizT, int dato){
	if(raizT == NULL){
		return NULL;
	}else if(raizT->dato == dato){
	    return raizT;
	}else if(raizT->dato<dato){
	buscar(raizT->der,dato);
}else{
	buscar(raizT->izq,dato);
}}

void postOrden(tipoArbolPtr raizT){
	if(raizT!=NULL){
		postOrden(raizT->izq);
		postOrden(raizT->der);
		printf("%3d", raizT->dato);
	}
	return ;
}

void preOrden(tipoArbolPtr raizT){
	if(raizT!=NULL){
		printf("%3d", raizT->dato);
		preOrden(raizT->izq);
		preOrden(raizT->der);
	}
	return ;
}

void enOrden(tipoArbolPtr raizT){
	if(raizT!=NULL){
		enOrden(raizT->izq);
		printf("%3d",raizT->dato);
		enOrden(raizT->der);
	}
	return ;
}


void modificar(tipoArbolPtr *raizT, int dato, int datoNuevo){
    tipoArbolPtr  act=*raizT;
    if(*raizT==NULL)
        printf("\nEl arbol esta vacio");
    else{
        act=buscar(*raizT,dato);
        if(act==NULL)
            printf("\nNo se encontro el dato");
        else if(dato==act->dato ){
            eliminar(raizT,dato);
            insertar(raizT,datoNuevo);
        }       
    }
    return ;
}

void maximo(tipoArbolPtr raizT){
	if(raizT== NULL){
		printf("\nEl arbol esta vacio");
		return ;
	}
	while(raizT->der!=NULL){
		raizT=raizT->der;
	}
	printf("\n el numero mas grande del arbol es: %d",raizT->dato);
return ;
}

void minimo(tipoArbolPtr raizT){
	if(raizT==NULL){
		printf("\n El arbol esta vacio");
		return;
	}
	while(raizT->izq!=NULL){
		raizT=raizT->izq;
	}
	printf("\n El numero mas peque�o del arbol es: %d",raizT->dato);
	return ;
	
}

void predecesor(tipoArbolPtr raizT, int num){
    if(raizT==NULL){
        printf("el arbol esta vacio.\n");
		return ;
		}
        raizT=buscar(raizT,num);
        if(raizT==NULL){
            printf("\nNo se encontro el dato");
            return ;}
         if(num==raizT->dato ){
            raizT=raizT->izq;                           
            if(raizT==NULL)
                printf("No tiene predecesor.\n");
            else{
                while (raizT->der!=NULL){                        
                    raizT=raizT->der;
                }
                printf("El predecesor de %d es: %d",num,raizT->dato);
            }           
        }
        return ;
}

void sucesor(tipoArbolPtr raizT, int num){
    if(raizT==NULL){
        printf("\nEl arbol esta vacio");
        return ;
        }
        raizT=buscar(raizT,num);
        if(raizT==NULL){
            printf("\nNo se encontro el dato");
            return ;}
			if(num==raizT->dato ){
            raizT=raizT->der;            
            if(raizT==NULL)
                printf("No tiene sucesor.\n");
            else{   
                while (raizT->izq!=NULL){                
                    raizT=raizT->izq;
                }

                printf("\nEl sucesor de %d es: %d",num,raizT->dato); 
            }       
        }
    return ;
}


void guardar(tipoArbolPtr raizT, char nom[]){
    FILE *arch = NULL;
    if ((arch = fopen(nom, "w")) != NULL) {
        if(raizT==NULL)
            printf("\n No hay datos para guardar");
        else
            guardarPreorden(raizT,arch);
        fclose(arch);
        printf("\n El archivo se guardo correctamente..........................................");
    }else
        printf("\nNo se pudo abrir el archivo");
}
void guardarPreorden(tipoArbolPtr raizT,FILE *archivo){
     if(raizT!=NULL){
        fprintf(archivo,"%d,",raizT->dato);       
        guardarPreorden(raizT->izq,archivo);
        guardarPreorden(raizT->der,archivo);
    } 
    return ;
}

