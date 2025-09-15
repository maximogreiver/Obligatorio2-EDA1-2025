#include "PilaInt.h"

#ifdef PILA_INT_IMP


struct Nodo {
    int dato;
    Nodo* sig;
};

struct _representacionPilaInt {
    Nodo* top;
    int tamano;
};

PilaInt crearPilaInt(){
    PilaInt p= new _representacionPilaInt;
    p->top=NULL;
    p->tamano=0;
    return p;
}

void push(PilaInt& p, int e) {
    Nodo* nuevo= new Nodo;
    nuevo->dato=e;
    nuevo->sig=p->top;
    p->top=nuevo;
    p->tamano++;
}

int top(PilaInt p) {
    assert(!esVacia(p));
	return p->top->dato;
}

void pop(PilaInt& p) {
    assert(!esVacia(p));
    Nodo* aBorrar= p->top;
    p->top=p->top->sig;
    delete aBorrar;
    aBorrar=NULL;
    p->tamano--;
}

unsigned int cantidadElementos(PilaInt p) {
	return p->tamano;
}

bool esVacia(PilaInt p) {
    return p->tamano==0;
}

PilaInt clon(PilaInt p) {
    PilaInt inv = crearPilaInt();
    PilaInt copia = crearPilaInt();

    // copio 2 veces p, una inv y otra para rearmar p
    PilaInt aux = crearPilaInt();
    while (!esVacia(p)) {
        int x = top(p);
        push(inv, x);
        push(aux, x);
        pop(p);
    }

    //volver a llenar p
    while (!esVacia(aux)) {
        push(p, top(aux));
        pop(aux);
    }
    destruir(aux);

   //copia
    while (!esVacia(inv)) {
        push(copia, top(inv));
        pop(inv);
    }
    destruir(inv);
    return copia;
}

void destruir(PilaInt& p) {
    while (!esVacia(p)){
        pop(p);
    }
    delete p;
    p=NULL;
}


#endif
