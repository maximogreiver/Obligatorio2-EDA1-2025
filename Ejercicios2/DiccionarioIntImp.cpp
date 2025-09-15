#include "DiccionarioInt.h"

#ifdef DICCIONARIO_INT_IMP

struct nodoHash {
    int dato;
    nodoHash* sig;
};
struct _representacionDiccionarioInt {
    nodoHash** tabla;
    int cantE;
    int cota;
};

//Funcion Auxiliar
//Pre: recibe 2 enteros
//Pos: devuelve el modulo de x en cota
int funcionHash( unsigned int x, int cota){
    return x % cota;
}

DiccionarioInt crearDiccionarioInt(unsigned int esperados) {
    DiccionarioInt d= new _representacionDiccionarioInt;
    if (esperados == 0) esperados = 1;
    d->tabla = new nodoHash* [esperados];
    for (int i=0;i<esperados;i++){
        d->tabla[i]=NULL;
    }
    d->cantE = 0;
    d->cota = esperados;
    return d;
}

//Funcion Auxiliar
//Pre: recibe un Diccionario
//Pos: devuelve el diccionario reacomodado a una nueva cota mayor que la anterior
void agrandar(DiccionarioInt &d){
    int nuevaCota = d->cota*2;
    nodoHash** nuevaTabla= new nodoHash*[nuevaCota];
    for (int i = 0; i < nuevaCota; i++) {
        nuevaTabla[i] = NULL;
    }
    for(int i=0; i<d->cota;i++){
        nodoHash* aux= d->tabla[i];
        while(aux){
            int pos= funcionHash(aux->dato,nuevaCota);
            nodoHash* nuevo= new nodoHash;
            //transcribo informacion que tenia el nodo anterior al nuevo
            nuevo->dato= aux->dato;
            nuevo->sig= nuevaTabla[pos];
            nuevaTabla[pos] = nuevo;
            nodoHash* aBorrar=aux;
            aux=aux->sig;
            delete aBorrar;
            aBorrar=NULL;
        }
    }
    delete[] d->tabla;
    d->tabla= nuevaTabla;
    d->cota=nuevaCota;
}



void agregar(DiccionarioInt& d, int e) {
    if ((((float)d->cantE)/((float)d->cota )) > 0.7) {
        agrandar(d);
    }
    if(!pertenece(d,e)){
        int pos= funcionHash(e, d->cota);
        nodoHash* nuevo= new nodoHash;
        nuevo->dato=e;
        nuevo->sig= d->tabla[pos];
        d->tabla[pos]=nuevo;
        d->cantE++;
    }
}

void borrar(DiccionarioInt& d, int e) {
    
    if(!pertenece(d,e)) return;
    
    int pos = funcionHash(e, d->cota);
    nodoHash* actual = d->tabla[pos];
    nodoHash* anterior = NULL;
    while (actual != NULL && actual->dato != e) {
        anterior = actual;
        actual = actual->sig;
    }

    if (actual != NULL) { // lo encontré
        if (anterior == NULL) { // es el primero de la lista, no lo modifique en ningun momento
            d->tabla[pos] = actual->sig;
        } else {
            anterior->sig = actual->sig;
        }
        delete actual;
        actual=NULL;
        d->cantE--;
    }
}


bool pertenece(DiccionarioInt d, int e) {
    if (d == NULL) return false;
    int pos = funcionHash(e, d->cota);
    nodoHash* actual = d->tabla[pos];
    while (actual != NULL) {
        if (actual->dato == e) return true;
        actual = actual->sig;
    }
    return false;
}


int elemento(DiccionarioInt d) {
    for (int i = 0; i < d->cota; ++i) {
        if (d->tabla[i] != NULL) {
            return d->tabla[i]->dato;
        }
    }
    return 0;
}

bool esVacio(DiccionarioInt d) {
	return d->cantE==0;
}

unsigned int cantidadElementos(DiccionarioInt d) {
    if(d) return d->cantE;
    return 0;
}

DiccionarioInt clon(DiccionarioInt d) {
    DiccionarioInt nuevo = crearDiccionarioInt(d->cota);
    for (int i = 0; i < d->cota; i++) {
        nodoHash* actual = d->tabla[i];
        nodoHash* ultimo = NULL;
        while (actual != NULL) {
            nodoHash* nuevoN = new nodoHash;
            nuevoN->dato = actual->dato;
            nuevoN->sig = NULL;
            
            if (ultimo == NULL) {
                nuevo->tabla[i] = nuevoN;
            } else {
                ultimo->sig = nuevoN;
            }
            
            ultimo = nuevoN; //me movi al ultimo para agregar, igual no deberia pasar xq el fc deberia andar debajo de 0.7
            nuevo->cantE++;
            actual = actual->sig;
        }
    }
	return nuevo;
}

void destruir(DiccionarioInt& d) {
    for (int i = 0; i < d->cota; i++) {
        nodoHash* actual = d->tabla[i];
        while (actual != NULL) {
            nodoHash* aBorrar = actual;
            actual = actual->sig;
            delete aBorrar;
            aBorrar=NULL;
        }
        d->tabla[i]=NULL;
    }
    delete[] d->tabla;
    d->tabla=NULL;
    
    delete d;
    d = NULL;
}


#endif
