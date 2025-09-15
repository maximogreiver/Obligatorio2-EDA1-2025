#include "MultisetInt.h"

#ifdef MULTISET_INT_IMP


struct NodoMS{
    int dato;
    int repeticiones;
    NodoMS* sig;
};

struct _representacionMultisetInt {
    NodoMS* lista;
    int cantE;
    
};

MultisetInt crearMultisetInt() {
    MultisetInt mset= new _representacionMultisetInt;
    mset->lista=NULL;
    mset->cantE=0;
	return mset;
}
//Funcion Auxiliar
//Pre: Recibe una lista, un entero, y una cantidad de ocurrencias
//Pos: Inserta al incio de la lista el entero con su cantidad de ocurrencias
void insComienzo(NodoMS* &l, int e, unsigned int ocurrencias){
    NodoMS* nuevo= new NodoMS;
    nuevo->dato=e;
    nuevo->repeticiones=ocurrencias;
    nuevo->sig=l;
    l=nuevo;
}

//Funcion Auxiliar
//Pre: Recibe una 2 enteros
//Pos: Devuelve el menor de ellos
int min(int a,int b){
    if (a<b) return a;
    return b;
}

void agregar(MultisetInt& s, int e, unsigned int ocurrencias){
    NodoMS* aux= s->lista;
    while(aux){
        if (aux->dato ==e){
            aux->repeticiones += ocurrencias;
            s->cantE += ocurrencias;
            return;
        }
        aux=aux->sig;
    }
    insComienzo(s->lista,e,ocurrencias);
    s->cantE += ocurrencias;
}

void borrar(MultisetInt& s, int e) {
    if (!pertenece(s,e)) return;
    NodoMS* actual = s->lista;
    NodoMS* anterior=NULL;
    while(actual){
        if (actual->dato == e){
            s->cantE --;
            actual->repeticiones--;
            if( actual->repeticiones==0){
                if (!anterior){
                    //principio
                    s->lista= actual->sig;
                }else{
                    anterior->sig=actual->sig;
                }
                delete actual;
                actual=NULL;
            }
            return;
        }
        anterior=actual;
        actual=actual->sig;
    }
}

bool pertenece(MultisetInt s, int e) {
    NodoMS* aux = s->lista;
    while(aux){
        if (aux->dato == e){
            return true;
        }
        aux=aux->sig;
    }
	return false;
}

MultisetInt unionConjuntos(MultisetInt s1, MultisetInt s2) {
    MultisetInt nuevo = crearMultisetInt();
    NodoMS* aux1 = s1->lista;
    while(aux1){
        agregar(nuevo,aux1->dato,aux1->repeticiones);
        aux1=aux1->sig;
    }
    NodoMS* aux2 = s2->lista;
    
    
    while(aux2){
        NodoMS* listaActual= nuevo->lista;
        bool encontre= false;
        while (listaActual){
            if (listaActual->dato== aux2->dato){
                if(listaActual->repeticiones < aux2->repeticiones){
                    nuevo->cantE += ( aux2->repeticiones - listaActual->repeticiones);
                    listaActual->repeticiones=aux2->repeticiones;
                }
                encontre=true;
            }
            listaActual=listaActual->sig;
        }
        if(!encontre){
            agregar(nuevo,aux2->dato,aux2->repeticiones);
        }
        aux2=aux2->sig;
    }
	return nuevo;
}

MultisetInt interseccionConjuntos(MultisetInt s1, MultisetInt s2) {
    MultisetInt ret= crearMultisetInt();
        NodoMS* aux1 = s1->lista;
        while(aux1){
            NodoMS* aux2 = s2->lista;
            while(aux2){
                if(aux1->dato==aux2->dato){
                    unsigned int minReps= min(aux1->repeticiones,aux2->repeticiones); //como es la interseccion guardo la minima cantidad
                    agregar(ret,aux1->dato, minReps);
                }
                aux2=aux2->sig;
            }
            aux1=aux1->sig;
        }

	return ret;
}

MultisetInt diferenciaConjuntos(MultisetInt s1, MultisetInt s2) { //comentarla
    MultisetInt ret= crearMultisetInt();
    NodoMS* aux1 = s1->lista;
    while(aux1){
        int reps= aux1->repeticiones;
        NodoMS* aux2 = s2->lista;
        while(aux2){
            if(aux1->dato==aux2->dato){
                reps -= aux2->repeticiones; //si el elemento esta en ambas, guardo la diferencia
            }
            aux2=aux2->sig;
        }
        if (reps>0){
            agregar(ret,aux1->dato, reps);
        }
        aux1=aux1->sig;
    }
    return ret;
}

bool contenidoEn(MultisetInt s1, MultisetInt s2) {
    NodoMS* aux1 = s1->lista;
    while (aux1) {
        NodoMS* aux2 = s2->lista;
        bool esta = false;
        while (aux2) {
            if (aux2->dato == aux1->dato && aux2->repeticiones >= aux1->repeticiones) {
                esta = true;
            }
            aux2 = aux2->sig;
        }
        if (!esta) return false;
        aux1 = aux1->sig;
    }
    return true;
}

int elemento(MultisetInt s) {
    assert(!esVacio(s));
    return s->lista->dato;
}

bool esVacio(MultisetInt s) {
	return s->lista==NULL;
}

unsigned int cantidadElementos(MultisetInt s) {
	return s->cantE;
}

void destruir(MultisetInt& s) {
    NodoMS* aux = s->lista;
    while (aux){
        NodoMS* aBorrar= aux;
        aux=aux->sig;
        delete aBorrar;
        aBorrar=NULL;
    }
    s->cantE=0;
    delete s;
    s=NULL;
}

MultisetInt clon(MultisetInt s) {
    MultisetInt ret= crearMultisetInt();
    NodoMS* aux = s->lista;
    while(aux){
        agregar(ret,aux->dato,aux->repeticiones);
        aux=aux->sig;
    }
    
	return ret;
}

#endif
