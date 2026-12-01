/*
Autores: 
Nerea López Fernández (NIP: 966496)
Carla Genoveva Cajal Pérez (NIP: 875406)
Eva Qiuxiang Campo Calvo (NIP: 926619)
*/

/*
Se ha utilizado el TAD Fecha y TAD generico Pila 
proporcionados por el profesorado de la asignatura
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

/*
 *Si en c hay algun item con identificador igual al de i, 
 *lo sustituye por i y devuelve true.
 *En caso contrario, deja c sin cambios y devuelve false
 */
template <typename T> bool actualizar(coleccion<T>& c, const T& i);

/*
 *Si en c hay algún ítem con identificador igual a ident, devuelve una colección igual a la
 *resultante de borrar ese ítem de la colección c. En caso contrario, devuelve una colección
 *igual a c
 */
template <typename T> void borrar(string ident, coleccion<T>& c);

/*
 *Devuelve verdad si y sólo si en c hay algún ítem con identificador igual a ident.
 */
template <typename T> bool esta(string ident, coleccion<T>& c);

/*
 *Si en c hay algún ítem con identificador igual a ident, lo devuelve en i y retornea true.
 *Parcial: operación no definida si en c no hay ningún ítem con identificador igual a ident.
 */
template <typename T> bool obtenerITF(string ident, coleccion<T>& c, T& i);

/*
 *Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
 *con fecha estrictamente anterior a f, y separados entre sí por la cadena
 *separador
 */
template <typename T> string obsoletos(Fecha f, string separador, coleccion<T>& c);

/*
 *Devuelve una colección igual a la resultante de eliminar de c todos los ítems con fecha
 *estrictamente anterior a f.
 */
template <typename T> void purgar(Fecha f, coleccion<T>& c);

/*
 *Devuelve verdad si y sólo si en c hay algún ítem i con tema igual a t.
 */
template <typename T> bool existeTema(string t, coleccion<T>& c);

 /*
  *Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
  *con tema igual a t, y separados entre sí por la cadena separador.
  */
template <typename T> string delTema(string t, string separador, coleccion<T>& c);

/*
 *Devuelve una colección igual a la resultante de eliminar de c todos los ítems i cuyo tema es
 *igual a t.
 */
template <typename T> void zanjarTema(string t, coleccion<T>& c);

/*
 *Devuelve verdad si y sólo si c no contiene ningún ítem.
 */
template <typename T> bool esVacia(coleccion<T>& c);

/*
 *Devuelve el número de ítems que hay en la colección c.
 */
template <typename T> int tamanyo(coleccion<T>& c);

//ITERADOR

/*
 *Inicializa el iterador para recorrer los ítems de la colección c en
 *orden lexicografico ascendente por identificador (in-orden), de forma
 *que el siguinte item a visitar sea el de menor identificador (situación 
 *de no haber visitado ningún ítem).
 */
template <typename T> void iniciarIterador(coleccion<T>& c);

/*
 *Devuelve verdad si queda algún ítem por visitar con el iterador de la colección c, devuelve
 *falso si ya se ha visitado el último ítem
 */
 template <typename T> bool existeSiguiente(coleccion<T>& c);

/*
 *Si quedan items por visitar con el iterador, devuelve en i el
 *siguiente item a visitar y retorna true. En caso contrario, devuelve false.
 *Parcial: la operación no está definida si no quedan ítems por visitar (no existeSiguiente?(c)).
 */
 template <typename T> bool siguiente(coleccion<T>& c,T& i);

/*
 *Prepara el iterador de la colección c para que se pueda visitar el siguiente ítem, entendiendo
 *por siguiente aquel ítem con (lexicográficamente) menor identificador de los todavía no
 *visitados y devuelve true. En caso contrario, devuelve false.
 *Parcial: la operación no está definida si no quedan ítems por visitar (no existeSiguiente?(c)).
 */
 template <typename T> bool avanza(coleccion<T>& c);

 //FIN predeclaracion del TAD GENERICO coleccion (Fin INTERFAZ)

/*
 * Función auxiliar
 * Elimina todos los ítems de la colección, liberando la memoria
 * dinámica utilizada y dejando la colección vacía.
 */
 template <typename T> void liberar(coleccion<T>& c);

 //PREDECLARACION DE FUNCIONES AUXILIARES DEL ABB
 /*
 * Devuelve el puntero al nodo de c con identificador ident, o nullptr si no existe.
 */
 template <typename T> typename coleccion<T>::Nodo* buscarNodo(const coleccion<T>& c, const string& ident);
/*
 * Si en el subarbol no hay ningun item con identificador id, inserta i mateniendo la 
 *propiedad de ABB y devuelve true. En caso contrario, no modifica el subarbol y devuelve false
 */
 template <typename T> void anyadirRec(typename coleccion<T>::Nodo*& p, const T& i, const string& id, bool& nuevo);
/*
 * Elimina el nodo con mayor identificador del subarbol y devuelve su item en maxDato.
 */
 template <typename T> void borrarMax(typename coleccion<T>::Nodo*& p, T& maxDato);
/*
 * Elimina el nodo apuntado por p manteniendo la propiedad de ABB y decrementa total
 */
 template <typename T> void eliminarNodo(typename coleccion<T>::Nodo*& p, int& total);
/*
 * Si en el subarbol existe un item con identificador igual a ident, elimina su nodo 
 * manteniendo la estructura de ABB. En caso contrario deja el subarbol sin cambios.
 */
 template <typename T> void borrarRec(typename coleccion<T>::Nodo*& p, const string& ident, int& total);

 /*
 * Recorre el subarbol, concatenando los identificadores con fecha anterior a f
 */
 template <typename T> void obsoletosRec(typename coleccion<T>::Nodo*& p, const Fecha& f, const string& separador, string& resultado, bool& primerElemento);

 /*
 * Recorre el subarbol y elimina todos los nodos con fecha anterior a f, actualizando total.
 */
 template <typename T> void purgarRec(typename coleccion<T>::Nodo*& p, const Fecha& f, int& total);

 /*
 * Devuelve true si y solo si, en el subarbol existe algun item con tema igual a t. 
 * En caso contrario devuelve false.
 */
 template <typename T> bool existeTemaRec(typename coleccion<T>::Nodo*& p, const string& t);

 /*
 * Recorre el subarbol concatenando en resultado los identificadores de los items con tema igual a t
 */
 template <typename T> void delTemaRec(typename coleccion<T>::Nodo*& p, const string& t, const string& separador, string& resultado, bool& primerElemento);

 /*
 * Recorre el subarbol y elimina todos los nodos con tema igual a t.
 */
 template <typename T> void zanjarTemaRec(typename coleccion<T>::Nodo*& p, const string& t, int& total);

 /*
 * Recorre el subarbol y libera la memoria dinámica utilizada por todos sus nodos, dejando el subarbol vacío.
 */
 template <typename T> void liberarRec(typename coleccion<T>::Nodo*& p);

 //DECLARACION DEL TAD GENERICO coleccion
 
template<typename T>
struct coleccion{
    friend void crear<T> (coleccion<T>& c);
    friend void anyadir<T>(coleccion<T>& c, const T& i);
    friend bool actualizar<T>(coleccion<T>& c, const T& i);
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
        struct Nodo{
            T dato; //item almacenado en el nodo
            Nodo* izq; //puntero al hijo izquierdo del nodo
            Nodo* der; //puntero al hijo derecho del nodo
        };
        Nodo* raiz; // puntero a la raiz del ABB
        int total; // total de elementos     
        Pila<Nodo*> iterador; // pila dinamica de punteros a nodos para el recorrido  


    //OPERACIONES AUXILIARES DEL ABB
    friend typename coleccion<T>::Nodo* buscarNodo<T>(const coleccion<T>& c, const string& ident);
    friend void anyadirRec<T>(typename coleccion<T>::Nodo*& p, const T& i, const string& id, bool& nuevo);
    friend void borrarMax<T>(typename coleccion<T>::Nodo*& p, T& maxDato);
    friend void eliminarNodo<T>(typename coleccion<T>::Nodo*& p, int& total);
    friend void borrarRec<T>(typename coleccion<T>::Nodo*& p, const string& ident, int& total);
    friend void obsoletosRec<T>(typename coleccion<T>::Nodo*& p, const Fecha& f, const string& separador, string& resultado, bool& primerElemento);
    friend void purgarRec<T>(typename coleccion<T>::Nodo*& p, const Fecha& f, int& total);
    friend bool existeTemaRec<T>(typename coleccion<T>::Nodo*& p, const string& t);
    friend void delTemaRec<T>(typename coleccion<T>::Nodo*& p, const string& t, const string& separador, string& resultado, bool& primerElemento);
    friend void zanjarTemaRec<T>(typename coleccion<T>::Nodo*& p, const string& t, int& total);
    friend void liberarRec<T>(typename coleccion<T>::Nodo*& p);
};

//FUNCIONES RECURSIVAS AUXILIARES DEL ABB
/*
 * Busca un nodo en el árbol con el identificador dado.
 */
template<typename T>
typename coleccion<T>::Nodo* buscarNodo(const coleccion<T>& c, const string& ident) {
    typename coleccion<T>::Nodo* actual = c.raiz;
    while(actual != nullptr && identificador(actual->dato) != ident) {
        if(ident < identificador(actual->dato)) {
            actual = actual->izq;
        } else {
            actual = actual->der;
        }
    }
    return actual;
}

/*Si el subarbol con raiz p no hay ningun identificador 
 *igual al de i, lo inserta manteniendo la propiedad de 
 *ABB y devuleve true, en caso contrario no modifica el 
 *subarbol y devuelve false
 */
template<typename T> 
void anyadirRec(typename coleccion<T>::Nodo*& p,const  T &i,const string& id, bool &nuevo) {
    if (p == nullptr) {
        p = new typename coleccion<T>::Nodo;
        p->dato = i;
        p->izq = nullptr;
        p->der = nullptr;
        nuevo=true;
    } else if( id < identificador(p->dato)) {
        anyadirRec<T>(p->izq, i, id, nuevo);
    } else if (id > identificador(p->dato)) {
        anyadirRec<T>(p->der, i, id, nuevo);
    } else {
        nuevo=false;
    }
}

/*
 *Precondicion: el subarbol tiene la raiz no vacia
 *Elimina el nodo con el identificador maximo del subárbol 
 *que apunta p, ademas devuelve su maxDato.
 */
template <typename T>
void borrarMax(typename coleccion<T>::Nodo*& p, T& maxDato){
    if(p->der == nullptr){
        maxDato = p->dato;
        typename coleccion<T>::Nodo* aux = p;
        p = p->izq;
        delete aux;
    }else{
        borrarMax(p->der, maxDato);
    }
}

/*
Precondición: p!=nullptr.
 *Elimina el nodo apuntado por p del ABB manteniendo la propiedad de orden (reemplazándolo por su hijo derecho, su hijo izquierdo o el máximo de subárbol izquierdo) y decrementa total en 1.
*/
template<typename T>
void eliminarNodo(typename coleccion<T>::Nodo*& p, int& total){
    if(p->izq == nullptr){
        typename coleccion<T>::Nodo* aux = p;
        p = p->der;
        delete aux;
    }else if(p->der == nullptr){
        typename coleccion<T>::Nodo* aux = p;
        p = p->izq;
        delete aux;
    }else{
        borrarMax(p->izq,p->dato);

    }
    total--;
}

/*
 *Si en el subarbol existe un item con identificador igual a ident, 
 *elimina su nodo manteniendo la estructura de ABB. 
 *En caso contrario deja el subarbol sin cambios.
*/
template<typename T>
void borrarRec(typename coleccion<T>::Nodo*& p, const string& ident, int& total){
    if(p != nullptr){
        if(ident < identificador(p->dato)){
            borrarRec<T>(p->izq, ident, total);
        }else if(ident > identificador(p->dato)){
            borrarRec<T>(p->der,ident, total);
        }else{
            eliminarNodo<T>(p,total);
        }
    }
}

/*
 *Recorre en post-orden el subarbol con raiz p, concatenando el resultado de los identificadores de los ítems cuya fecha es estrictamente anterior a f, separados por la cadena separador. Actualiza primerElemento.
*/
template <typename T>
void obsoletosRec(typename coleccion<T>::Nodo*& p, const Fecha& f, const string& separador, string& resultado, bool& primerElemento){
    if(p!=nullptr){ //post orden -> de izq a dcha y a la raiz
        obsoletosRec<T>(p->izq, f, separador, resultado, primerElemento);
        obsoletosRec<T>(p->der, f, separador, resultado, primerElemento);
        if(anterior(fecha(p->dato),f)){//si la fecha del dato es anterior a la fecha
            if(!primerElemento){
                resultado += separador;
            }
            resultado += identificador(p->dato);
            primerElemento = false;
        }

    }
}
/*
Recorre el subárbol con raíz p en post-orden y elimina todos los nodos cuya fecha es estrictamente anterior a f, manteniendo la propiedad de ABB y actualizando total.
*/
template <typename T> 
void purgarRec(typename coleccion<T>::Nodo*& p, const Fecha& f, int& total){
    if(p != nullptr){
        purgarRec<T>(p->izq, f, total);
        purgarRec<T>(p->der, f, total);
        if(anterior(fecha(p->dato), f)){
            eliminarNodo<T>(p,total);
        }

    }
}
/*
Devuelve verdad si y sólo si en el subárbol con raíz p existe algún ítem cuyo tema es igual a t.
*/
template <typename T>
bool existeTemaRec(typename coleccion<T>::Nodo*& p, const string& t){
    if(p == nullptr){
        return false;
    } else if (tema(p->dato) == t){
        return true;
    } else {
        return(existeTemaRec<T>(p->izq, t) || existeTemaRec<T>(p->der, t));
    }
}
/*
Recorre el subárbol con raíz p en pre-orden y concatena en resultado los identificadores de los ítems cuyo tema es igual a t, separados por la cadena separador. Actualiza primerElemento.
*/
template <typename T>
void delTemaRec(typename coleccion<T>::Nodo*& p, const string& t, const string& separador, string& resultado, bool& primerElemento){
    if(p != nullptr){ //preorden
        if(tema(p->dato) == t){
            if(!primerElemento){
                resultado += separador;
            }
            resultado += identificador(p->dato);
            primerElemento = false;
        }
        delTemaRec<T>(p->izq, t, separador, resultado, primerElemento);
        delTemaRec<T>(p->der, t, separador, resultado, primerElemento);
    }
}
/*
Recorre el subárbol con raíz p en post-orden y elimina todos los nodos cuyo tema es igual a t, manteniendo la propiedad de ABB y actualizando total.
*/
template <typename T>
void zanjarTemaRec(typename coleccion<T>::Nodo*& p, const string& t, int& total){
    if(p != nullptr){
        zanjarTemaRec<T>(p->izq, t, total);
        zanjarTemaRec<T>    (p->der, t, total);
        if(tema(p->dato) == t){
            eliminarNodo<T>(p, total);
        }
    }
}
/*
Libera en post-orden toda la memoria dinámica ocupada por los nodos del subárbol con raíz p y deja p apuntando a nullptr.
*/
template <typename T>
void liberarRec(typename coleccion<T>::Nodo*& p){
    if( p != nullptr){
        liberarRec<T>(p->izq);
        liberarRec<T>(p->der);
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

/*
Si en c no hay ningún ítem con identificador igual al de i, añade el ítem i a la colección c. En caso contrario, deja la colección c igual.
*/
template<typename T> 
void anyadir(coleccion<T>& c, const T& i) {
    bool nuevo = false;
    const string id = identificador(i);
    anyadirRec<T>(c.raiz, i, id, nuevo);
    if (nuevo){
        c.total++;
    }
}
 
/*
 Si en c existe un ítem con el mismo identificador que i,
 lo sustituye por i y devuelve true.
 Si no existe, deja la colección igual y devuelve false.
*/
template<typename T>
bool actualizar(coleccion<T>& c, const T& i) {
    typename coleccion<T>::Nodo* actual = buscarNodo(c, identificador(i));
    if (actual != nullptr){
        actual->dato = i;
        return true;
    } else {
        return false;
    }
}

/*
 Si en c hay algún ítem con identificador igual a ident, devuelve una colección igual a la
 resultante de borrar ese ítem de la colección c. En caso contrario, devuelve una colección
 igual a c
 */
template<typename T> 
void borrar(string ident, coleccion<T>& c) {
    borrarRec<T>(c.raiz, ident, c.total);
}

/*
Devuelve verdad si y sólo si en c hay algún ítem con identificador igual a ident.
*/
template<typename T> //MODIFICADA
bool esta(string ident, coleccion<T>& c) {
    bool existe = (buscarNodo<T>(c, ident) != nullptr);
    return existe;
}

/*
Si en c hay algún ítem con identificador igual a ident, devuelve dicho ítem.
 Parcial: operación no definida si en c no hay ningún ítem con identificador igual a ident.
 */
template<typename T> 
bool obtenerITF(string ident, coleccion<T>& c, T& i) {
    typename coleccion<T>::Nodo* actual = buscarNodo(c, ident);
    if (actual != nullptr){
        i = actual->dato;
        return true;
    }
    return false;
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
    obsoletosRec<T>(c.raiz, f, separador, resultado, primerElemento);
    return resultado;
}

/*
 Devuelve una colección igual a la resultante de eliminar de c todos los ítems con fecha
 estrictamente anterior a f.
 */
template<typename T> 
void purgar(Fecha f, coleccion<T>& c) {
    purgarRec<T>(c.raiz, f, c.total);
}

/*
 Devuelve verdad si y sólo si en c hay algún ítem i con tema igual a t.
 */
template<typename T> 
bool existeTema(string t, coleccion<T>& c) {
    return existeTemaRec<T>(c.raiz, t);
}

/*
 Devuelve la cadena resultante de concatenar los identificadores de todos los ítems que hay en c
 con tema igual a t, y separados entre sí por la cadena separador.}
 */
template<typename T> 
string delTema(string t, string separador, coleccion<T>& c) {
    string resultado = "";
    bool primerElemento = true;
    delTemaRec<T>(c.raiz, t, separador, resultado, primerElemento);
    return resultado;
}

/*
 Devuelve una colección igual a la resultante de eliminar de c todos los ítems i cuyo tema es
 igual a t.
 */
template<typename T> 
void zanjarTema(string t, coleccion<T>& c) {
    zanjarTemaRec<T>(c.raiz, t, c.total);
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
    typename coleccion<T>::Nodo* aux = c.raiz;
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
        typename coleccion<T>::Nodo* aux = nullptr;
        bool error;
        cima(c.iterador, aux, error);
        if(!error){
            i = aux->dato;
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
        typename coleccion<T>::Nodo* aux = nullptr;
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
    liberarRec<T>(c.raiz);
    liberar(c.iterador);
    c.total = 0;
}

#endif //fin de coleccionITF.hpp