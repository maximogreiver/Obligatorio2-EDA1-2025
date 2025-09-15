#include "Ejercicios.h"

//Funcion Auxiliar
//Pre: Recibe un ABB y una Lista
//Pos:Inserta los elementos del ABB de manera inOrder en la lista
void EnlistarInorden(NodoABInt* a, ListaOrdInt& l) {
    if (a) {
        EnlistarInorden(a->izq, l);
        agregar(l, a->dato);
        EnlistarInorden(a->der, l);
    }
}

ListaOrdInt Enlistar(NodoABInt* a){
    ListaOrdInt ret=crearListaOrdInt();
    EnlistarInorden(a,ret);
    return ret;
}

ListaOrdInt UnionListaOrd(ListaOrdInt l1, ListaOrdInt l2)
{
    ListaOrdInt ret=crearListaOrdInt();
    ListaOrdInt c1= clon(l1);
    ListaOrdInt c2= clon(l2);
    while (!esVacia(c1) && !esVacia(c2)){
        if (minimo(c1) < minimo(c2)){
            agregar(ret,minimo(c1));
            borrar(c1,minimo(c1));
        }else{
            agregar(ret,minimo(c2));
            borrar(c2,minimo(c2));
        }
    }
    while (!esVacia(c1)){
        agregar(ret,minimo(c1));
        borrar(c1,minimo(c1));
    }
    while(!esVacia(c2)){
        agregar(ret,minimo(c2));
        borrar(c2,minimo(c2));
    }
    destruir(c1);
    destruir(c2);
	return ret;
}

bool EstaContenida(PilaInt p1, PilaInt p2){
    if (esVacia(p1)) return true;

    PilaInt c1= clon(p1);
    PilaInt c2= clon(p2);
    PilaInt aux1=crearPilaInt();
    PilaInt aux2= crearPilaInt();

    while (!esVacia(c1)) {
        int x = top(c1);
        pop(c1);
        int cuantosXen1 = 1;
    
        while (!esVacia(c1)) { //cuento cuantos 'x' quedan en la pila y ademas guardo los otros en aux
            int y = top(c1);
            pop(c1);
            if (x == y) {
                cuantosXen1++;
            } else {
                push(aux1, y);
                //en aux me guardo los que no sean x
            }
        }
        //vuelvo a meter los != x que saque de c1
        while (!esVacia(aux1)) {
            push(c1, top(aux1));
            pop(aux1);
        }
        int cuantosXen2 = 0; // contar cuantas veces aparecer x en c2
        while (!esVacia(c2)) {
            int z = top(c2);
            pop(c2);
            if (z == x) {
                cuantosXen2++;
            }
            push(aux2, z);
        }
        // rearmo c2
          while (!esVacia(aux2)) {
              push(c2, top(aux2));
              pop(aux2);
          }
        
        
          if (cuantosXen1 > cuantosXen2) { //si me pase de cantidad, false
              destruir(c1);
              destruir(c2);
              destruir(aux1);
              destruir(aux2);
              return false;
          }
      }
    
    destruir(c1);
    destruir(c2);
    destruir(aux1);
    destruir(aux2);
    return true;
}


ListaOrdInt ObtenerRepetidos(MultisetInt m) {
    ListaOrdInt ret= crearListaOrdInt();
    MultisetInt copiaMS= clon(m);
    while(!esVacio(copiaMS)){
        int elem= elemento(copiaMS);
        int cantApariciones=0;
        
        while (pertenece(copiaMS, elem)){
            borrar(copiaMS, elem);
            cantApariciones++;
        }
        //de ese if voy a salir con la cantidad de veces que aparece elem
        
        if(cantApariciones>1){ //se repite ese elem
            agregar(ret, elem);
        }
    }
    destruir(copiaMS);
	return ret;
}

MultisetInt Xor(MultisetInt m1, MultisetInt m2){
    MultisetInt ret= crearMultisetInt();
    MultisetInt copia1= clon(m1);
    MultisetInt copia2= clon(m2);
    
    MultisetInt dif1=diferenciaConjuntos(copia1, copia2);
    MultisetInt dif2=diferenciaConjuntos(copia2, copia1);
    
    destruir(copia1);
    destruir(copia2);
    ret= unionConjuntos(dif1, dif2);
    destruir(dif1);
    destruir(dif2);
	return ret;
}

ColaPrioridadInt MenorPrioridad(ColaPrioridadInt c) {
    if(esVacia(c)) return crearColaPrioridadInt(0);
    ColaPrioridadInt recorrida1= clon(c);
    int tamanoC=0;
    int menor = principioPrioridad(recorrida1);
    
    while(!esVacia(recorrida1)){
        int prioridadActual = principioPrioridad(recorrida1);
        if (prioridadActual < menor ){
            menor=prioridadActual;
            //como cambio la prioridad reseteo contador
            tamanoC=0;
        }
        tamanoC++;
        desencolar(recorrida1);
    }
    destruir(recorrida1);
    
    ColaPrioridadInt recorrida2= clon(c);
    ColaPrioridadInt ret= crearColaPrioridadInt(tamanoC);
    while(!esVacia(recorrida2)){
        if( principioPrioridad(recorrida2) == menor){
            encolar(ret,principio(recorrida2),principioPrioridad(recorrida2));
        }
        desencolar(recorrida2);
    }
    destruir(recorrida2);
	return ret;
}

