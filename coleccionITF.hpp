/*
Autores: 
Nerea López Fernández (NIP: 966496)
Carla Genoveva Cajal Pérez (NIP: 875406)
Eva Qiuxiang Campo Calvo (NIP: 926619)
*/



#ifndef COLECCION_HPP
#define COLECCION_HPP

#include <iostream>
#include <string>
#include "fecha.hpp"
#include "piladinamica.hpp"
using namespace std;

//PREDECLARACION DEL TAD GENERICO coleccion (inicio INTERFAZ)

template <typename T> struct coleccion;

/* Crea una colección de ITF vacía, sin ítems.
*/
template <typename T> void crear (coleccion<T>& c);

/*Si en c no hay ningún ítem con identificador igual al de i, devuelve una colección igual a la
 resultante de añadir el ítem i a la colección c. En caso contrario, devuelve una colección
 igual a c
 */
template <typename T> void anyadir(coleccion<T>& c, const T& i);

/*Si en c no hay ningún ítem con identificador igual al de i, devuelve una colección igual a c. En
 caso contrario, devuelve una colección igual a la resultante de sustituir en c el ítem que tenía
 identificador igual al de i, por e
 */
template <typename T> void actualizar(coleccion<T>& c, const T& i);

/*Si en c hay algún ítem con identificador igual a ident, devuelve una colección igual a la
 resultante de borrar ese ítem de la colección c. En caso contrario, devuelve una colección
 igual a c
 */
template <typename T> void borrar(string ident, coleccion<T>& c);

/*Devuelve verdad si y sólo si en c hay algún ítem con identificador igual a ident.
*/
template <typename T> bool esta(string ident, coleccion<T>& c);

/*Si en c hay algún ítem con identificador igual a ident, devuelve dicho ítem.
 Parcial: operación no definida si en c no hay ningún ítem con identificador igual a ident.
 */
template <typename T> bool obtenerITF(string ident, coleccion<T>& c, T& i);

/*Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
 con fecha estrictamente anterior a f, y separados entre sí por la cadena
 separador
 */
template <typename T> string obsoletos(Fecha f, string separador, coleccion<T>& c);

/*Devuelve una colección igual a la resultante de eliminar de c todos los ítems con fecha
 estrictamente anterior a f.
 */
template <typename T> void purgar(Fecha f, coleccion<T>& c);

/*Devuelve verdad si y sólo si en c hay algún ítem i con tema igual a t.
 */
template <typename T> bool existeTema(string t, coleccion<T>& c);

 /*Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
 con tema igual a t, y separados entre sí por la cadena separador.}
 */
template <typename T> string delTema(string t, string separador, coleccion<T>& c);

/*Devuelve una colección igual a la resultante de eliminar de c todos los ítems i cuyo tema es
 igual a t.
 */
template <typename T> void zanjarTema(string t, coleccion<T>& c);

/*Devuelve verdad si y sólo si c no contiene ningún ítem.}
 */
template <typename T> bool esVacia(coleccion<T>& c);

/*Devuelve el número de ítems que hay en la colección c.
*/
template <typename T> int tamanyo(coleccion<T>& c);

//ITERADOR

/*Inicializa el iterador para recorrer los ítems de la colección c, de forma que el siguiente
 ítem a visitar sea el que tiene el identificador (lexicográficamente) menor (situación de no
 haber visitado ningún ítem.
 */
template <typename T> void iniciarIterador(coleccion<T>& c);

/*Devuelve verdad si queda algún ítem por visitar con el iterador de la colección c, devuelve
 falso si ya se ha visitado el último ítem
 */
 template <typename T> bool existeSiguiente(coleccion<T>& c);

/*Devuelve el siguiente ítem a visitar con el iterador de la colección c.
 Parcial: la operación no está definida si no quedan ítems por visitar (no existeSiguiente?(c)).
 */
 template <typename T> bool siguiente(coleccion<T>& c,T& i);

/*Prepara el iterador de la colección c para que se pueda visitar el siguiente ítem, entendiendo
 por siguiente aquel ítem con (lexicográficamente) menor identificador de los todavía no
 visitados.
 Parcial: la operación no está definida si no quedan ítems por visitar (no existeSiguiente?(c)).
 */
 template <typename T> bool avanza(coleccion<T>& c);

 //FIN predeclaracion del TAD GENERICO coleccion (Fin INTERFAZ)

/*
 * Función auxiliar
 * Elimina todos los ítems de la colección, liberando la memoria
 * dinámica utilizada y dejando la colección vacía.
 */
 template <typename T> void liberar(coleccion<T>& c);

//Nodo del arbol binario de busqueda
template <typename T>
struct Nodo{
    T dato;
    Nodo<T>* izq;
    Nodo<T>* der;
};

 //DECLARACION DEL TAD GENERICO coleccion
 
template<typename T>
struct coleccion{
    friend void crear<T> (coleccion<T>& c);
    friend void anyadir<T>(coleccion<T>& c, const T& i);
    friend void actualizar<T>(coleccion<T>& c, const T& i);
    friend void borrar<T>(string ident, coleccion<T>& c);
    friend bool esta<T>(string ident, coleccion<T>& c);
    friend bool obtenerITF<T>(string ident, coleccion<T>& c, T& i);
    friend string obsoletos<T>(Fecha f, string separador, coleccion<T>& c);
    friend void purgar<T>(Fecha f, coleccion<T>& c);
    friend bool existeTema<T>(string t, coleccion<T>& c);
    friend string delTema<T>(string t, string separador, coleccion<T>& c);
    friend void zanjarTema<T>(string t, coleccion<T>& c);
    friend bool esVacia<T>(coleccion<T>& c);
    friend int tamanyo<T>(coleccion<T>& c);
    //OPERACIONES ITERADOR 
    friend void iniciarIterador<T>(coleccion<T>& c);
    friend bool existeSiguiente<T>(coleccion<T>& c);
    friend bool siguiente<T>(coleccion<T>& c,T& i);
    friend bool avanza<T>(coleccion<T>& c);
    // Función auxiliar para liberar la memoria
    friend void liberar<T>(coleccion<T>& c);
    private: //declaracion de la representacion interna del tipo 
        Nodo<T>* raiz; // raíz del árbol
        int total; // total de elementos     
        Pila<Nodo<T>*> iterador; // para poder usar el iterador 
};

//FUNCIONES RECURSIVAS AUXILIARES DEL ABB

/*Si en c no hay ningún ítem con identificador igual al de i, devuelve una colección igual a la
 resultante de añadir el ítem i a la colección c. En caso contrario, devuelve una colección
 igual a c
 */
template<typename T> 
void anyadirRec(Nodo*& p,const  T &i, bool &nuevo) {
    if (p == nullptr) {
        p = new typename coleccion <T>:: Nodo;
        p->dato = i;
        p->izq = nullptr;
        p->der = nullptr;
        nuevo=true;
    } else if( identificador(i) < identificador(p->dato)) {
        anyadirRec<T>(p->izq, i, nuevo);
    } else if (identificador(i) > identificador(p->dato)) {
        anyadirRec<T>(p->der, i, nuevo);
    } else {
        nuevo=false;
    }
}

template <typename T>
void borrarMax(Nodo*& p, T& maxDato){
    if(p->der == nullptr){
        maxDato = p->dato;
        typename Nodo* aux = p;
        p = p->izq;
        delete aux;
    }else{
        borrarMax(p->der, maxDato);
    }
}

template<typename T>
void eliminarNodo(Nodo*& p, int& total){
    if(p->izq == nullptr){
        typename Nodo* aux = p;
        p = p->der;
        detele aux;
    }else if(){
        typename Nodo* aux = p;
        p = p->izq;
        detele aux;
    }else{
        borrarMax(p->izq,p->dato);

    }
    total--;
}

template<typename T>
void borrarRec(Nodo*& p, const string& ident, int& total){
    if(p != nullptr){
        if(ident < identificador(p->dato)){
            borrarRec(p->izq, ident, total);
        }else if(){
            borrarRec(p->der,ident, total);
        }else{
            eliminarNodo(p,total);
        }
    }
}

template <typename T>
void obsoletosRec(Nodo*& p, const Fecha& f, const string& separador, string& resultado, bool& primerElemento){
    if(p!=nullptr){ //post orden -> de izq a dcha y a la raiz
        obsoletosRec(p->izq, f, separador, resultado, primerElemento);
        obsoletosRec(p->der, f, separador, resultado, primerElemento);
        if(anterior(fecha(p->dato),f)){//si la fecha del dato es anterior a la fecha
            if(!primerElemento){
                resultado += separador;
            }
            resultado += identificador(p->dato);
            primerElemento = false;
        }

    }
}

template <typename T> 
void purgarRec(Nodo*& p, const Fecha& f, int& total){
    if(p != nullptr){
        purgarRec(p->izq, f, total);
        purgarRec(p->der, f, total);
        if(anterior(fecha(p->dato), f)){
            eliminarNodo(p,total);
        }

    }
}

template <typename T>
void existeTemaRec(Nodo*& p, const string& t){
    if(p == nullptr){
        return false;
    } else if (tema(p->dato) == t){
        return true;
    } else {
        return(existeTemaRec(p->izq, t) || existeTemaRec(p->der, t));
    }
}

template <typename T>
void delTemaRec(Nodo*& p, const string& t, const string& separador, string& resultado, bool& primerElemento){
    if(p != nullptr){ //preorden
        if(tema(p->dato) == t){
            if(!primerElemento){
                resultado += separador;
            }
            resultado += identificador(p->dato);
            primerElemento = false;
        }
    }
    delTemaRec(p->izq, t, separador, resultado, primerElemento);
    delTemaRec(p->der, t, separador, resultado, primerElemento);
}

template <typename T>
void zanjarTemaRec(Nodo*& p, const string& t, int& total){
    if(p != nullptr){
        zanjarTemaRec(p->izq, t, total);
        zanjarTemaRec(p->der, t, total);
        if(tema(p->dato) == t){
            eliminarNodo(p, total);
        }
    }
}

template <typename T>
void liberarRec(Nodo*& p){
    if( p != nullptr){
        liberarRec(p->izq);
        liberarRec(p->der);
        delete p;
        p = nullptr;
    }
}


 
// IMPLEMENTACION DE LAS OPERACIONES DEL TAD GENERICO coleccion

/* 
 *Crea una colección de ITF vacía, sin ítems.
 */
template<typename T> //MODIFICADA
void crear(coleccion<T>& c) {
    c.raiz = nullptr;
    c.total = 0; //todo vacío
    crearVacia(c.iterador); //crear la pila
}


template<typename T> 
void anyadir(coleccion<T>& c, const T& i) {
    
    bool nuevo = false;
    anyadirRec(c.raiz, i nuevo);
    if (nuevo){
        c.total++;
    }
}

/*Si en c no hay ningún ítem con identificador igual al de i, devuelve una colección igual a c. En
 caso contrario, devuelve una colección igual a la resultante de sustituir en c el ítem que tenía
 identificador igual al de i, por e
 */
template<typename T> //MODIFICADA
void actualizar(coleccion<T>& c, const T& i) {
    Nodo* actual = c.raiz;
    bool encontrado = false;
    while(actual!=nullptr && !encontrado) {
        if(identificador(i) == identificador(actual->dato)) {
            actual->dato = i;
            encontrado = true;
        } else if (identificador(i) < identificador(actual->dato)) {
            actual = actual->izq;
        } else {
            actual = actual->der;
        }
    }
}

/*
 Si en c hay algún ítem con identificador igual a ident, devuelve una colección igual a la
 resultante de borrar ese ítem de la colección c. En caso contrario, devuelve una colección
 igual a c
 */
template<typename T> 
void borrar(string ident, coleccion<T>& c) {
    borrarRec(c.raiz, ident, c.total);
}

/*
Devuelve verdad si y sólo si en c hay algún ítem con identificador igual a ident.
*/
template<typename T> //MODIFICADA
bool esta(string ident, coleccion<T>& c) {
    typename coleccion <T>::Nodo* actual = c.raiz;
    while(actual!=nullptr) {
        if(ident == identificador(actual->dato)) {
             return true;
        } else if (ident < identificador(actual->dato)) {
            actual = actual->izq;
        } else {
            actual = actual->der;
        }
    }
    return false;
}

/*
Si en c hay algún ítem con identificador igual a ident, devuelve dicho ítem.
 Parcial: operación no definida si en c no hay ningún ítem con identificador igual a ident.
 */
template<typename T> 
bool obtenerITF(string ident, coleccion<T>& c, T& i) {
    typename coleccion <T>::Nodo* actual = c.raiz;
    while(actual!=nullptr && identificador(actual->dato)!=ident) {
        if(ident < identificador(actual->dato)) {
             actual = actual->izq;
        } else {
            actual = actual->der;
        }
    }
    if (actual != nullptr) { 
        i = actual->dato; 
        return true; // elemento existe en c 
    } else { 
        return false; // elemento no existe en c 
    }
}

/*
 Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
 con fecha estrictamente anterior a f, y separados entre sí por la cadena
 separador
 */
template<typename T> //POSTORDEN
string obsoletos(Fecha f, string separador, coleccion<T>& c) {
    string resultado="";
    bool primerElemento = true; //controla donde coloca el separador
    obsoletosRec(c.raiz, f, separador, resultado, primerElemento);
    return resultado;
}

/*
 Devuelve una colección igual a la resultante de eliminar de c todos los ítems con fecha
 estrictamente anterior a f.
 */
template<typename T> 
void purgar(Fecha f, coleccion<T>& c) {
    purgarRec(c.raiz, f, c.total);
}

/*
 Devuelve verdad si y sólo si en c hay algún ítem i con tema igual a t.
 */
template<typename T> 
bool existeTema(string t, coleccion<T>& c) {
    return existeTemaRec(c.raiz, t);
}

/*
 Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
 con tema igual a t, y separados entre sí por la cadena separador.}
 */
template<typename T> 
string delTema(string t, string separador, coleccion<T>& c) {
    string resultado = "";
    bool primerElemento = true;
    delTemaRec(c.raiz, t, separador, resultado, primerElemento);
    return resultado;
}

/*
 Devuelve una colección igual a la resultante de eliminar de c todos los ítems i cuyo tema es
 igual a t.
 */
template<typename T> 
void zanjarTema(string t, coleccion<T>& c) {
    zanjarTemaRec(c.raiz, t, c.total);
}

/*
 Devuelve verdad si y sólo si c no contiene ningún ítem.}
 */
template<typename T> //MODIFICADA
bool esVacia(coleccion<T>& c) {
    return (c.raiz == nullptr);
}

/*
 Devuelve el número de ítems que hay en la colección c.
*/
template<typename T> //MODIFICADA
int tamanyo(coleccion<T>& c) {
    return c.total;
}

/*
Inicializa el iterador para recorrer los ítems de la colección c, de forma que el siguiente
 ítem a visitar sea el que tiene el identificador (lexicográficamente) menor (situación de no
 haber visitado ningún ítem.
 */
template<typename T> 
void iniciarIterador(coleccion<T>& c) {
    liberar(c.iterador);
    typename coleccion <T>::Nodo* aux = c.raiz;
    while(aux != nullptr){
        apilar(c.iterador, aux);
        aux = aux->izq;
    }
}

/*
Devuelve verdad si queda algún ítem por visitar con el iterador de la colección c, devuelve
 falso si ya se ha visitado el último ítem
 */
template<typename T> 
bool existeSiguiente(coleccion<T>& c) {
    return !esVacia(c.iterador);
}

/*
 Devuelve el siguiente ítem a visitar con el iterador de la colección c.
 Parcial: la operación no está definida si no quedan ítems por visitar (no existeSiguiente?(c)).
 */
template<typename T> 
bool siguiente(coleccion<T>& c, T& i) {
    bool exito = false;
    if (existeSiguiente(c)) {
        typename coleccion <T>::Nodo* aux = nullptr;
        bool error;
        cima(c.iterador, aux, error);
        if(!error){
            i = c.iterador->dato;
            exito = true;
        }
    } 
    return exito;
}

/*
 Prepara el iterador de la colección c para que se pueda visitar el siguiente ítem, entendiendo
 por siguiente aquel ítem con (lexicográficamente) menor identificador de los todavía no
 visitados.
 Parcial: la operación no está definida si no quedan ítems por visitar (no existeSiguiente?(c)).
 */
template<typename T> 
bool avanza(coleccion<T>& c) {
    bool exito = false;
    if (existeSiguiente(c)) {
        typename coleccion <T>::Nodo* aux = nullptr;
        bool error;
        cima(c.iterador, aux, error);
        desapilar(c.iterador);

        aux = aux->der;
        while( aux != nullptr){
            apilar(c.iterador, aux);
            aux = aux->izq;
        }     
        exito = true;
    } 
    return exito;
}

/*
 * Función auxiliar
 * Elimina todos los ítems de la colección, liberando la memoria
 * dinámica utilizada y dejando la colección vacía.
 */
template <typename T>
void liberar(coleccion<T>& c) {
    liberarRec(c.raiz);
    liberar(c.iterador);
    c.total = 0;
}

#endif //fin de coleccionITF.hpp