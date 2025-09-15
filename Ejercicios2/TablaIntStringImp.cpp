#include "TablaIntString.h"

#ifdef TABLA_INT_STRING_IMP

//Si necestita otra estructura se puede definir aqui

struct NodoT{
     char* string;
     int clave;
    NodoT* sig;
};

struct _representacionTablaIntString {
    NodoT** tabla;
    int cota;
    int cantE;
};

//Funcion Auxiliar
//Pre: recibe 2 enteros
//Pos: devuelve el modulo de x en cota
 int fHash( unsigned int x, int cota){
    return x % cota;
}

//Funcion Auxiliar
//Pre: Recibe dos string
//Pos: Copia el string y lo devuelve.
char *copiaDeUnString(const char *recibido) {
    int i = 0;
    while (recibido[i] != '\0'){
        i++;
    }
    
    char* nuevo= new char[i+1];
    for (int j = 0; j < i ; j++) {
        nuevo[j] = recibido[j];
    }
    
    nuevo[i]='\0';
    return nuevo;
}

TablaIntString crearTablaIntString(unsigned int esperados) {
    TablaIntString t= new _representacionTablaIntString;
    t->tabla= new NodoT* [esperados]();
    t->cantE=0;
    t->cota=esperados;
	return t;
}

//Funcion Auxiliar
//Pre: recibe un TablaIntString
//Pos: devuelve la tabla reacomodada a una nueva cota mayor que la anterior
void reHash(TablaIntString &t){
    int nuevaCota= t->cota*2;
    NodoT** nuevaTabla= new NodoT* [nuevaCota]();
    for (int i=0; i< t->cota; i++){
        NodoT* aux=t->tabla[i];
        while(aux){
            int pos= fHash(aux->clave,nuevaCota);
            NodoT* nuevoNodo= new NodoT;
            nuevoNodo->clave=aux->clave;
            nuevoNodo->string= copiaDeUnString(aux->string);
            nuevoNodo->sig = nuevaTabla[pos];
            nuevaTabla[pos] =nuevoNodo;
            
            NodoT* aBorrar= aux;
            aux=aux->sig;
            delete[] aBorrar->string;
            delete aBorrar;
            aBorrar=NULL;
        }
    }
    delete[] t->tabla;
    t->tabla=nuevaTabla;
    t->cota=nuevaCota;
}

void agregar(TablaIntString& t, int d, const char* r) {
    if (((float)t->cantE / (float)t->cota) > 0.7) {
        reHash(t);
    }
    int pos= fHash(d,t->cota);
    NodoT* aux= t->tabla[pos];
    while(aux){
        if(aux->clave==d){
            delete[] aux->string;
            aux->string= copiaDeUnString(r);
            return;
        }
        aux = aux->sig;
    }
    NodoT* nuevo= new NodoT;
    nuevo->clave=d;
    nuevo->string= copiaDeUnString(r);;
    nuevo->sig= t->tabla[pos];
    t->tabla[pos] = nuevo;
    //lo agregue entonces sumo
    t->cantE++;
}

bool estaDefinida(TablaIntString t, int d) {
    int pos= fHash(d,t->cota);
    NodoT* aux= t->tabla[pos];
    while (aux){
        if (aux->clave == d) return true;
        aux=aux->sig;
    }
	return false;
}

const char* recuperar(TablaIntString t, int d) {
    assert(estaDefinida(t,d));
    int pos= fHash(d,t->cota);
    NodoT* aux= t->tabla[pos];
    while (aux){
        if (aux->clave == d) return aux->string;
        aux=aux->sig;
    }
	return NULL;
}

void borrar(TablaIntString& t, int d) {
    
    int pos = fHash(d, t->cota);
    NodoT* actual = t->tabla[pos];
    NodoT* anterior = NULL;
    while (actual && actual->clave != d) {
        anterior = actual;
        actual = actual->sig;
    }

    if (actual) { // lo encontré
        if (anterior == NULL) { // es el primero de la lista, no lo toque en ningun momento
            t->tabla[pos] = actual->sig;
        } else {
            anterior->sig = actual->sig; //metido en el medio o final
        }
        delete[] actual->string;
        delete actual;
        t->cantE--;
        
        actual=NULL;
    
    }
}

int elemento(TablaIntString t) {
    assert(!esVacia(t));
    for (int i = 0; i < t->cota; i++) {
        if (t->tabla[i] != NULL) {
            return t->tabla[i]->clave;
        }
    }
    return 0;
}



bool esVacia(TablaIntString t) {
	return t->cantE==0;
}

unsigned int cantidadElementos(TablaIntString t) {
	return t->cantE;
}

void destruir(TablaIntString& t) {
    for (int i = 0; i < t->cota; i++) {
        NodoT* actual = t->tabla[i];
        while (actual) {
            NodoT* aBorrar = actual;
            actual = actual->sig;
            delete[] aBorrar->string;
            delete aBorrar;
            aBorrar=NULL;
        }
        t->tabla[i]=NULL;
    }
    delete[] t->tabla;
    t->tabla=NULL;
    delete t;
    t = NULL;
}



TablaIntString clon(TablaIntString t) {
    TablaIntString nuevo = crearTablaIntString(t->cota);
    for (int i = 0; i < t->cota; i++) {
        NodoT* actual = t->tabla[i];
        NodoT* ultimo = NULL;
        while (actual) {
            NodoT* nuevoN = new NodoT;
            char* copia = copiaDeUnString(actual->string);
            nuevoN->string = copia;
            nuevoN->clave= actual->clave;
            nuevoN->sig = NULL;
            
            if (!ultimo) {
                nuevo->tabla[i] = nuevoN;
            } else {
                ultimo->sig = nuevoN;
            }
            
            ultimo = nuevoN;
            //me movi al ultimo para agregar, igual no deberia pasar xq el fc deberia andar debajo de 0.7
            nuevo->cantE++;
            actual = actual->sig;
        }
    }
    return nuevo;
}

#endif
