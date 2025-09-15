#include "ColaInt.h"

#ifdef COLA_INT_IMP

struct Nodo {
    int dato;
    Nodo* sig;
};

struct _representacionColaInt {
    Nodo* frente;
    Nodo* ult;
    int tamano;
};

ColaInt crearColaInt() {
    ColaInt c = new _representacionColaInt;
    c->frente=NULL;
    c->ult=NULL;
    c->tamano=0;
    return c;
}

void encolar(ColaInt& c, int e) {
    Nodo* nuevo = new Nodo;
    nuevo->dato = e;
    nuevo->sig = NULL;

    if (c->frente == NULL){
        c->frente = nuevo;
        c->ult = nuevo;
    } else {
        c->ult->sig = nuevo;
        c->ult = nuevo;
    }

    c->tamano++;
}

int principio(ColaInt c) {
    assert(!esVacia(c));
	return c->frente->dato;
}

void desencolar(ColaInt& c) {
    assert(!esVacia(c));
    Nodo* aBorrar = c->frente;
    c->frente = c->frente->sig;
    delete aBorrar;
    aBorrar=NULL;
    c->tamano--;

    if (c->frente == NULL) { //no hay frente, se termino
        c->ult = NULL;
    }
}

bool esVacia(ColaInt c) {
	return c->tamano==0;
}

unsigned int cantidadElementos(ColaInt c) {
	return c->tamano;
}

ColaInt clon(ColaInt c) {
    ColaInt copia = crearColaInt();
    Nodo* actual = c->frente;
    while (actual != NULL) {
        encolar(copia, actual->dato);
        actual = actual->sig;
    }
    return copia;
}

void destruir(ColaInt& c) {
    if (c==NULL) return;
    while (!esVacia(c)) {
           desencolar(c);
    }
    delete c;
    c=NULL;
}

#endif
