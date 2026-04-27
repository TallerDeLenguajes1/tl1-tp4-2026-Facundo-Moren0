#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Tarea{
    int TareaID;//Numérico autoincremental comenzando en 1000
    char *Descripcion; //
    int Duracion; // entre 10 – 100
} Tarea;

typedef struct Nodo{
    Tarea T;
    struct Nodo *Siguiente; 
} Nodo;

Nodo *CrearTareaNodo(int *pContador);
void InsertarAlFinal(Nodo **lista,int *pContador);
void MostrarLista(Nodo *lista);
void MoverARealizados(Nodo **pendientes, Nodo **realizados, int idBuscado);

int main(){

    srand(time(NULL));

    int idContador = 999;
    int *pIdContador = &idContador;

    Nodo *pendientesLista = NULL;
    Nodo *realizadosLista = NULL;

    InsertarAlFinal(&pendientesLista,pIdContador);
    InsertarAlFinal(&pendientesLista,pIdContador);
    InsertarAlFinal(&pendientesLista,pIdContador);
    InsertarAlFinal(&pendientesLista,pIdContador);

    MostrarLista(pendientesLista);
    MostrarLista(realizadosLista);

    MoverARealizados(&pendientesLista,&realizadosLista,1002);

    MostrarLista(pendientesLista);
    MostrarLista(realizadosLista);
    
    return 0;
}

Nodo *CrearTareaNodo(int *pContador){
    Nodo *nuevoNodo = (Nodo *)malloc(sizeof(Nodo));

    nuevoNodo->T.TareaID = ++(*pContador);
    nuevoNodo->T.Descripcion = "PENDIENTE";
    nuevoNodo->T.Duracion = (rand() % 90) + 10;

    nuevoNodo->Siguiente = NULL;

    return nuevoNodo;
}

void InsertarAlFinal(Nodo **lista,int *pContador){
    
    Nodo *nuevoNodo = CrearTareaNodo(pContador);

    Nodo *Aux = *lista;

    if (*lista == NULL) {
        *lista = nuevoNodo;
        return;
    }
   

    while (Aux->Siguiente != NULL){
        Aux = Aux->Siguiente;
    }

    Aux->Siguiente = nuevoNodo;
}
    

void MostrarLista(Nodo *lista){

    Nodo *Aux = lista;

    if(Aux == NULL){
        printf("\n\n--Lista vacia--\n\n");
        return;
    }else{

        printf("\n\n///  Comienzo Lista  ///\n\n");
        while(Aux->Siguiente != NULL){
            printf("============= NODO ===================\n");
            printf(" Tarea ID : %d\n", Aux->T.TareaID);
            printf(" Descripcion     : %s\n", Aux->T.Descripcion);
            printf(" Duracion  : %d\n", Aux->T.Duracion);
            printf("--------------------------------\n");
            printf("--------------------------------\n");

            Aux = Aux->Siguiente;
        }

        printf("============= NODO ===================\n");
        printf(" Tarea ID : %d\n", Aux->T.TareaID);
        printf(" Descripcion: %s\n", Aux->T.Descripcion);
        printf(" Duracion  : %d\n", Aux->T.Duracion);
        printf("--------------------------------\n");
        printf("--------------------------------\n");
    }
}


void MoverARealizados(Nodo **pendientes, Nodo **realizados, int idBuscado){

    Nodo *Aux = *pendientes;
    Nodo *Buscado = NULL;
    Nodo *nodoAnterior = NULL;


    if (*pendientes == NULL) {
        return;
    }
   
    while (Aux != NULL){
        if(Aux->T.TareaID == idBuscado){
            Buscado = Aux;
            break;
        }
        nodoAnterior = Aux;
        Aux = Aux->Siguiente;
    }

    if (nodoAnterior == NULL)
        *pendientes = Buscado->Siguiente; 
    else{
        nodoAnterior->Siguiente = Buscado->Siguiente;
    }




    Aux = *realizados;

    if (*realizados == NULL) {
        Buscado->Siguiente = NULL;
        *realizados = Buscado;
        return;
    }
   

    while (Aux->Siguiente != NULL){
        Aux = Aux->Siguiente;
    }

    Buscado->Siguiente = NULL;
    Aux->Siguiente = Buscado;

}
