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

Nodo *CrearTareaNodo(int *pContador, char *descripcion, int duracion);
void InsertarAlFinal(Nodo **lista,int *pContador, char *descripcion, int duracion);
void MostrarListaNodo(Nodo *lista);
void MoverARealizados(Nodo **pendientes, Nodo **realizados, int idBuscado);
void InterfazMoverARealizados(Nodo **pendientes, Nodo **realizados);
void BuscarTareaPorId(Nodo **pendientes, Nodo **realizados, int idBuscado);
void BuscarTareaPorClave(Nodo **pendientes, Nodo **realizados, char *clave);

int main(){

    srand(time(NULL));

    int idContador = 999;
    int *pIdContador = &idContador;

    Nodo *pendientesLista = NULL;
    Nodo *realizadosLista = NULL;

    char opcion;

    do {
        char *descripcion = (char *)malloc(100 * sizeof(char));
        int duracion = 0;

        printf("Ingrese descripcion: ");
        scanf(" %[^\n]", descripcion);

        do {
            printf("Ingrese duracion (10-100): ");
            scanf("%d", &duracion);
            if(duracion < 10 || duracion > 100)
                printf("Duracion invalida, intente de nuevo.\n");
        } while (duracion < 10 || duracion > 100);

        InsertarAlFinal(&pendientesLista, pIdContador, descripcion, duracion);

        printf("Desea ingresar otra tarea? (s/n): ");
        scanf(" %c", &opcion);

    } while (opcion == 's' || opcion == 'S');

    InterfazMoverARealizados(&pendientesLista,&realizadosLista);

    char opcionBusqueda;

    do {
        printf("\n===== BUSQUEDA DE TAREAS =====\n");
        printf("1. Buscar por ID\n");
        printf("2. Buscar por descripcion\n");
        printf("0. Salir\n");
        printf("Ingrese opcion: ");

        int opcion;
        scanf("%d", &opcion);

        if(opcion == 1){
            int id;
            printf("Ingrese el ID de la tarea: ");
            scanf("%d", &id);
            BuscarTareaPorId(&pendientesLista, &realizadosLista, id);

        } else if(opcion == 2){
            char clave[100];
            printf("Ingrese la descripcion de la tarea: ");
            scanf(" %[^\n]", clave);
            BuscarTareaPorClave(&pendientesLista, &realizadosLista, clave);

        } else if(opcion != 0){
            printf("Opcion invalida.\n");
        }

        if(opcion != 0){
            printf("\nDesea realizar otra busqueda? (s/n): ");
            scanf(" %c", &opcionBusqueda);
        } else {
            break;
        }

    } while (opcionBusqueda == 's' || opcionBusqueda == 'S');

    /*
    InsertarAlFinal(&pendientesLista,pIdContador);
    InsertarAlFinal(&pendientesLista,pIdContador);
    InsertarAlFinal(&pendientesLista,pIdContador);
    InsertarAlFinal(&pendientesLista,pIdContador);

    MostrarLista(pendientesLista);
    MostrarLista(realizadosLista);

    MoverARealizados(&pendientesLista,&realizadosLista,1002);
    
    MostrarListaNodo(pendientesLista);
    MostrarListaNodo(realizadosLista);
    */
    return 0;
}

Nodo *CrearTareaNodo(int *pContador, char *descripcion, int duracion){
    Nodo *nuevoNodo = (Nodo *)malloc(sizeof(Nodo));

    nuevoNodo->T.TareaID = ++(*pContador);
    nuevoNodo->T.Descripcion = descripcion;
    nuevoNodo->T.Duracion = duracion;

    nuevoNodo->Siguiente = NULL;

    return nuevoNodo;
}

void InsertarAlFinal(Nodo **lista,int *pContador, char *descripcion, int duracion){
    
    Nodo *nuevoNodo = CrearTareaNodo(pContador,descripcion,duracion);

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
    

void MostrarListaNodo(Nodo *lista){

    Nodo *Aux = lista;

    if(Aux == NULL){
        printf("\n\n--Lista vacia--\n\n");
        return;
    }else{

        printf("\n\n///  Comienzo Lista  ///\n\n");
        while(Aux->Siguiente != NULL){
            printf("============= NODO ===================\n");
            printf(" Tarea ID : %d\n", Aux->T.TareaID);
            printf(" Descripcion: %s\n", Aux->T.Descripcion);
            printf(" Duracion  : %d\n min", Aux->T.Duracion);
            printf("--------------------------------\n");
            printf("--------------------------------\n");

            Aux = Aux->Siguiente;
        }

        printf("============= NODO ===================\n");
        printf(" Tarea ID : %d\n", Aux->T.TareaID);
        printf(" Descripcion: %s\n", Aux->T.Descripcion);
        printf(" Duracion  : %d\n min", Aux->T.Duracion);
        printf("--------------------------------\n");
        printf("--------------------------------\n");
    }
}


void MostrarLista(Nodo *lista){

    Nodo *Aux = lista;

    if(Aux == NULL){
        printf("\n-- Lista vacia --\n");
        return;
    }

    printf("\n+---------+------------------------+----------+\n");
    printf("|   ID    | Descripcion            | Duracion |\n");
    printf("+---------+------------------------+----------+\n");

    while(Aux != NULL){
        printf("| %-7d | %-22s | %-8d min|\n",
            Aux->T.TareaID,
            Aux->T.Descripcion,
            Aux->T.Duracion);
        Aux = Aux->Siguiente;
    }

    printf("+---------+------------------------+----------+\n");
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

void InterfazMoverARealizados(Nodo **pendientes, Nodo **realizados){

    if(*pendientes == NULL){
        printf("\nNo hay tareas pendientes.\n");
        return;
    }

    char opcion;

    printf("\n===== TAREAS PENDIENTES =====\n");
    MostrarLista(*pendientes);

    printf("\n===== TAREAS REALIZADAS =====\n");
    MostrarLista(*realizados);

    do {

        int id;
        printf("\nIngrese el ID de la tarea realizada: ");
        scanf("%d", &id);

        // verificar que el id existe
        Nodo *Aux = *pendientes;
        int encontrado = 0;
        while(Aux != NULL){
            if(Aux->T.TareaID == id){
                encontrado = 1;
                break;
            }
            Aux = Aux->Siguiente;
        }

        if(!encontrado){
            printf("ID invalido, intente de nuevo.\n");
        } else {
            MoverARealizados(pendientes, realizados, id);
            printf("Tarea %d movida a realizados.\n", id);
        }

        if(*pendientes == NULL){
            printf("\nNo quedan tareas pendientes.\n");
            break;
        }

        printf("\nDesea marcar otra tarea como realizada? (s/n): ");
        scanf(" %c", &opcion);

    } while (opcion == 's' || opcion == 'S');

    printf("\n===== TAREAS PENDIENTES =====\n");
    MostrarLista(*pendientes);
    
    printf("\n===== TAREAS REALIZADAS =====\n");
    MostrarLista(*realizados);
}


void BuscarTareaPorId(Nodo **pendientes, Nodo **realizados, int idBuscado){

    char *estado;

    Nodo *Buscado = NULL;

    Nodo *Aux = *pendientes;


    if (*pendientes == NULL) {
        return;
    }
   
    while (Aux != NULL){
        if(Aux->T.TareaID == idBuscado){
            Buscado = Aux;
            estado = "En lista de pendientes";
            break;
        }
        Aux = Aux->Siguiente;
    }

    if(Buscado == NULL){

        Aux = *realizados;

        while (Aux != NULL){
            if(Aux->T.TareaID == idBuscado){
                Buscado = Aux;
                estado = "En lista de realizados";
                break;
            }
            Aux = Aux->Siguiente;
        }
    }

    if(Buscado == NULL){
        printf("No se encontro una tarea con id (%d)",idBuscado);
    }else{
        printf("======== %s =========\n",estado);
        printf(" Tarea ID : %d\n", Buscado->T.TareaID);
        printf(" Descripcion: %s\n", Buscado->T.Descripcion);
        printf(" Duracion  : %d min\n", Buscado->T.Duracion);
        printf("--------------------------------\n");
        printf("--------------------------------\n");
    }

}

void BuscarTareaPorClave(Nodo **pendientes, Nodo **realizados, char *clave){

    char *estado;

    Nodo *Buscado = NULL;

    Nodo *Aux = *pendientes;


    if (*pendientes == NULL) {
        return;
    }
   
    while (Aux != NULL){
        if(Aux->T.Descripcion == clave){
            Buscado = Aux;
            estado = "En lista de pendientes";
            break;
        }
        Aux = Aux->Siguiente;
    }

    if(Buscado == NULL){

        Aux = *realizados;

        while (Aux != NULL){
            if(strcmp(Aux->T.Descripcion, clave) == 0){
                Buscado = Aux;
                estado = "En lista de realizados";
                break;
            }
            Aux = Aux->Siguiente;
        }
    }

    if(Buscado == NULL){
        printf("No se encontro una tarea con clave (%s)",clave);
    }else{
        printf("======== %s =========\n",estado);
        printf(" Tarea ID : %d\n", Buscado->T.TareaID);
        printf(" Descripcion: %s\n", Buscado->T.Descripcion);
        printf(" Duracion  : %dmin\n", Buscado->T.Duracion);
        printf("--------------------------------\n");
        printf("--------------------------------\n");
    }

}