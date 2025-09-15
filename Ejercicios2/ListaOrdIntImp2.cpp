#include "ListaOrdInt.h"

#ifdef LISTA_ORD_INT_IMP_2

struct Nodo {
    int dato;
    Nodo* izq;
    Nodo* der;
};

struct _representacionListaOrdInt {
    Nodo* t;
    int tamano;
};

ListaOrdInt crearListaOrdInt() {
    ListaOrdInt l= new _representacionListaOrdInt;
    l->t=NULL;
    l->tamano=0;
    return l;
}
//Funcion Auiliar
//Pre: t es un abb(puede ser vacio)
//Pos: se agrega nuevo nodo al t(abb)
void agregarABB(Nodo* &t, int e) {
    if (t == NULL) {
        Nodo* nuevo = new Nodo;
        nuevo->dato = e;
        nuevo->izq = NULL;
        nuevo->der = NULL;
        t=nuevo;
    } else if (e < t->dato) {
        agregarABB(t->izq, e);
    } else {
        agregarABB(t->der, e);
    }
}
//Funcion Auiliar
//Pre: t es un ABB no vacio
//Pos: elimina el nodo con el valor minimo del abb
void borrarMinimoABB(Nodo* &t) {
    if (t->izq == NULL) {
        Nodo* aBorrar = t;
        t = t->der;
        delete aBorrar;
        aBorrar=NULL;
    } else {
        borrarMinimoABB(t->izq);
    }
}
//Funcion Auiliar
//Pre: t es un ABB no vacio
//Pos: elimina el nodo con el valor maximo del abb
void borrarMaximoABB(Nodo* &t) {
    if (t->der == NULL) {
        Nodo* aBorrar = t;
        t = t->izq;
        delete aBorrar;
        aBorrar=NULL;
    } else {
        borrarMaximoABB(t->der);
    }
}
//Funcion Auiliar
//Pre: t es un ABB no vacio
//Pos: retorna un puntero al nodo con el valor mínimo en el ABB
Nodo* minimoABB(Nodo* t){
    if (t->izq==NULL) return t;
    return minimoABB(t->izq);
}

//Funcion Auiliar
//Pre: t es un ABB no vacio
//Pos: retorna un puntero al nodo con el valor maximo en el ABB
Nodo* maximoABB(Nodo* t){
    if (t->der==NULL) return t;
    return maximoABB(t->der);
}

//Funcion Auiliar
//Pre: t es un ABB
//Pos: si existe nodo con dato e, lo elimina y mantiene la estructura del ABB.
// devuelve true ssi se eliminó un nodo
bool borrarABB(Nodo* &t, int e){

    if (!t) return false; //caso base, no encontre el valor
    
    if(e < t->dato){
        return borrarABB(t->izq, e);
    }else if (e > t->dato) {
         return borrarABB(t->der, e);
    }else { //estoy parado en donde tengo que borrar
        if (t->izq == NULL){ // caso nodo con 1 hijo o ninguno
            Nodo* aux = t;
            t = t->der;
            delete aux;
            aux=NULL;
        }else if (t->der == NULL){
            Nodo* aux = t;
            t = t->izq;
            delete aux;
            aux=NULL;
        }else { // caso 2 hijos buscar mínimo por t derecho
            Nodo* NodoMin = minimoABB(t->der);
            t->dato = NodoMin->dato;
            borrarABB(t->der, NodoMin->dato);
        }
        return true; //borre algo, aviso a borrar
    }
}

//Funcion Auiliar
//Pre: t es un ABB
//Pos: retorna puntero al nodo con dato e, o NULL si no existe
Nodo* existeABB(Nodo* t, int e){
    if (!t) return NULL;
    if (t->dato == e) return t;
    if (e < t->dato) return existeABB(t->izq, e);
    return existeABB(t->der, e);
}

//Funcion Auiliar
//Pre: t es un ABB
//Pos: retorna un nuevo ABB que es copia de t sin compartir memoria
Nodo* clonABB(Nodo* &t){
    if (!t) return NULL;
        
    Nodo* nuevo= new Nodo;
    nuevo->dato=t->dato;
    nuevo->izq=clonABB(t->izq);
    nuevo->der=clonABB(t->der);
    return nuevo;
}

//Funcion Auiliar
//Pre: t es un ABB
//Pos: libera toda la memoria que se reservo en los nodos de t
void destruirABB(Nodo* t) {
    if (t == NULL) return;
    destruirABB(t->izq);
    destruirABB(t->der);
    delete t;
    t=NULL;
}

void agregar(ListaOrdInt& l, int e) {
    agregarABB(l->t, e);
    l->tamano++;
}

void borrarMinimo(ListaOrdInt& l) {
    if (!esVacia(l)) {
        borrarMinimoABB(l->t);
        l->tamano--;
    }
}

void borrarMaximo(ListaOrdInt& l) {
    if (!esVacia(l)) {
        borrarMaximoABB(l->t);
        l->tamano--;
    }
}

void borrar(ListaOrdInt& l, int e) {
    if (!esVacia(l)) {
        if (borrarABB(l->t, e)) {
            l->tamano--;
        }
    }
}

int minimo(ListaOrdInt l) {
    assert(!esVacia(l));
    return minimoABB(l->t)->dato;
}

int maximo(ListaOrdInt l) {
    assert(!esVacia(l));
    return maximoABB(l->t)->dato;
}



bool existe(ListaOrdInt l, int e) {
    if (existeABB(l->t,e)) return true;
    return false;
}

bool esVacia(ListaOrdInt l) {
    return l->tamano == 0;
}

unsigned int cantidadElementos(ListaOrdInt l) {
    return l->tamano;

}

ListaOrdInt clon(ListaOrdInt l) {
    ListaOrdInt clonada= crearListaOrdInt();
    clonada->t = clonABB(l->t);
    clonada->tamano = l->tamano;
    return clonada;
}

void destruir(ListaOrdInt& l) {
    destruirABB(l->t);
    l->t=NULL;
    l->tamano=0;
    delete l;
    l=NULL;
}



#endif
