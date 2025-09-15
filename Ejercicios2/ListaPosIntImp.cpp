#include "ListaPosInt.h"

#ifdef LISTA_POS_INT_IMP

//Si necestita otra estructura se puede definir aqui

struct _representacionListaPosInt {
    int* array;
    unsigned int tamanoAct;
    unsigned int tamanoMax;
};
unsigned int tamanoInicial = 8;



ListaPosInt crearListaPosInt(){
    ListaPosInt l = new _representacionListaPosInt;
    l->tamanoMax = tamanoInicial;
    l->tamanoAct = 0;
    l->array = new int[l->tamanoMax];
    return l;
    
}
void agrandar(ListaPosInt &l, unsigned int x) { // posicion a la que quiero agregar
    int nuevoTam = l->tamanoMax*2;
    while ( nuevoTam <= x){
        nuevoTam = nuevoTam*2;
    }
    
    int* nuevoArray = new int[nuevoTam];
    for (unsigned int i = 0; i < l->tamanoAct; i++) {
        nuevoArray[i] = l->array[i];
    }
    delete[] l->array;
    l->array = nuevoArray;
    l->tamanoMax = nuevoTam;
}


void agregar(ListaPosInt& l, int e, unsigned int pos){
        
    if (pos > l->tamanoMax) {
        agrandar(l, pos);
    }
        // si pos es mayor o igual al largo, agregamos al final
        if (pos >= l->tamanoAct) {
            l->array[l->tamanoAct] = e;
        } else {
            //moverlos
            int i = l->tamanoAct;
            while (i > pos) {
                l->array[i] = l->array[i - 1];
                i--;
            }
            l->array[pos] = e;
        }
        l->tamanoAct++;
}

void borrar(ListaPosInt& l, unsigned int pos){
    if (pos >= l->tamanoAct) return;
    
    for (unsigned int i = pos + 1; i < l->tamanoAct; i++){
            l->array[i - 1] = l->array[i];
    }

    l->tamanoAct--;
}

int elemento(ListaPosInt l, unsigned int pos){
    return l->array[pos];
}

bool esVacia(ListaPosInt l){
    return l->tamanoAct==0;
}

unsigned int cantidadElementos(ListaPosInt l){
    return l->tamanoAct;
}

ListaPosInt clon(ListaPosInt l){
    ListaPosInt nuevo=crearListaPosInt();
    nuevo->tamanoMax=l->tamanoMax;
    nuevo->tamanoAct=l->tamanoAct;
    nuevo->array= new int[nuevo->tamanoMax];
    
    for (int i=0;i< l->tamanoAct;i++){
        nuevo->array[i]= l->array[i];
    }
    return nuevo;
}

void destruir(ListaPosInt& l){
    delete[] l->array;
    l->array=NULL;
    l->tamanoAct=0;
    l->tamanoMax=0;
    delete l;
    l = NULL;
    
}
#endif

