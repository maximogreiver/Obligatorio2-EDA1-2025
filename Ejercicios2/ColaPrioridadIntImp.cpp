#include "ColaPrioridadInt.h"

#ifdef COLAPRIORIDAD_INT_IMP

//Si necestita otra estructura se puede definir aqui
struct NodoC {
    int dato;
    int prioridad;
    NodoC* sig;
};


struct _representacionColaPrioridadInt {
    NodoC* cola;
    unsigned int cota;
    int cantE;
};

//Funcion Auxiliar
//Pre: recibe una lista, un enetero y una prioridad
//Pos: Inserta al incio de la lista el entero con su prioridad;
void insertarInicio( NodoC* &l,int e ,int p){
    NodoC* nuevo= new NodoC;
    nuevo->prioridad=p;
    nuevo->dato=e;
    nuevo->sig=l;
    l=nuevo;
}

ColaPrioridadInt crearColaPrioridadInt(unsigned int cota) {
    ColaPrioridadInt cp = new _representacionColaPrioridadInt;
    cp->cola= NULL;
    cp->cantE=0;
    cp->cota=cota;
	return cp;
}

void encolar(ColaPrioridadInt& c, int e, int p) {
    assert(!esLlena(c));
    if(c->cantE >= c->cota) return;
        //puedo agregar
    if ( c->cola==NULL || c->cola->prioridad < p ){
        insertarInicio(c->cola,e,p);
    }else{
        NodoC* aux= c->cola;
        while(aux->sig && aux->sig->prioridad >= p){
            aux=aux->sig;
        }
        NodoC* nuevo= new NodoC;
        nuevo->dato=e;
        nuevo->prioridad=p;
        nuevo->sig= aux->sig;
        aux->sig= nuevo;
    }
    c->cantE++;
    
}

int principio(ColaPrioridadInt c) {
    assert(!esVacia(c));
	return c->cola->dato;
}

int principioPrioridad(ColaPrioridadInt c) {
    assert(!esVacia(c));
	return c->cola->prioridad;
}

void desencolar(ColaPrioridadInt& c) {
    assert(!esVacia(c));
    if (!c->cola) return;
    NodoC* aBorrar= c->cola;
    c->cola= c->cola->sig;
    delete aBorrar;
    aBorrar=NULL;
    c->cantE--;
    
}

bool esVacia(ColaPrioridadInt c) {
	return c->cola==NULL;
}

bool esLlena(ColaPrioridadInt c) {
	return c->cantE==c->cota;
}

unsigned int cantidadElementos(ColaPrioridadInt c) {
	return c->cantE;
}

ColaPrioridadInt clon(ColaPrioridadInt c) {
    ColaPrioridadInt ret= crearColaPrioridadInt(c->cota);
    NodoC* aux = c->cola;
    while(aux){
        encolar(ret,aux->dato, aux->prioridad);
        aux=aux->sig;
    }
	return ret;
}

void destruir(ColaPrioridadInt& c) {
    NodoC* aux= c->cola;
    while(aux){
        NodoC* aBorrar= aux;
        aux=aux->sig;
        delete aBorrar;
        aBorrar=NULL;
        c->cantE--;
    }
    c->cota=0;
    delete c;
    c=NULL;
}

#endif
