#include <iostream>
using namespace std;

/*
Realizar un programa C++ que permita gestionar un Árbol Binario de Búsqueda. El programa
debe permitir insertar, buscar y eliminar un nodo; además de presentar (utilizando cualquiera
de los recorridos) el árbol de acuerdo a las reglas que existen para el árbol binario de búsqueda.

Autores:
Abigail José Mariñez Matías - 1126970
Angel Gabriel Sanchez Taveras - 1128068
Emely Mariee Garcia Castillo - 1128405
Ernesto Isaac Reyes Cabrera - 1128834
Manuel Emil De León Tavarez - 1126872
Miguel Andrés Flaquer Castillo - 1128212

Fecha: 15/9/2025
*/

struct Nodo
{
    int dato;
    Nodo* der;
    Nodo* izq;
    Nodo* padre;
};

Nodo* arbol = NULL;


//Creacion
Nodo* crearNodo(int n, Nodo* padre)
{
    Nodo* nuevo_nodo = new Nodo();

    nuevo_nodo->dato = n;
    nuevo_nodo->der = NULL;
    nuevo_nodo->izq = NULL;
    nuevo_nodo->padre = padre;

    return nuevo_nodo;
}

//Insercion
bool insertarNodo(Nodo*& arbol, int n, Nodo* padre)
{
    if (arbol == NULL) // si el nodo esta vacio, aqui es donde insertamos.
    {
        Nodo* nuevo_nodo = crearNodo(n, padre);
        arbol = nuevo_nodo;
        return true; // insercion exitosa
    }
    else // si el arbol tiene nodos.
    {
        int valorRaiz = arbol->dato;
        if (n == valorRaiz)
        {
            return false; // falla: el elemento es un duplicado.
        }
        else if (n < valorRaiz)
        {
            // pasamos el resultado de la llamada recursiva
            return insertarNodo(arbol->izq, n, arbol);
        }
        else
        {
            // pasamos el resultado de la llamada recursiva
            return insertarNodo(arbol->der, n, arbol);
        }
    }
}

//Busqueda
bool busqueda(Nodo* arbol, int n)
{
    if (arbol == NULL) //si el nodo es null
    {
        return false;
    }
    else if (arbol->dato == n) //si el nodo en el que estamos es el que estamos buscando
    {
        return true;
    }
    else if (n < arbol->dato) //es menor al que estamos buscando
    {
        return busqueda(arbol->izq, n);
    }
    else //es mayor al que estamos buscando
    {
        return busqueda(arbol->der, n);
    }
}


//funciones que se usan a la hora de eliminar un nodo

//funcion para determinar el nodo mas izquierdo posible
Nodo* minimo(Nodo* arbol)
{
    if (arbol == NULL) //si el arbol esta vacio
    {
        return NULL;
    }
    if (arbol->izq) //si tiene hijo izquierdo
    {
        return minimo(arbol->izq); //buscamos la parte mas izquierda posible
    }
    else //si no tiene hijo izquierdo
    {
        return arbol; //retornamos el mismo nodo
    }
}



//funcion para reemplazar dos nodos
void reemplazar(Nodo* nodoAReemplazar, Nodo* nuevoNodo)
{
    if (nodoAReemplazar->padre) //si el nodo a reemplazar TIENE padre
    {
        //se determina si el nodo a reemplazar era hijo izquierdo o derecho para hacer el cambio
        if (nodoAReemplazar == nodoAReemplazar->padre->izq)
        {
            nodoAReemplazar->padre->izq = nuevoNodo;
        }
        else if (nodoAReemplazar == nodoAReemplazar->padre->der)
        {
            nodoAReemplazar->padre->der = nuevoNodo;
        }
    }
    else //si no tiene padre, significa que es el nodo raíz
    {
        arbol = nuevoNodo; //se actualiza el puntero global 'arbol'
    }

    if (nuevoNodo) //si el nuevo nodo existe
    {
        //se le asigna su nuevo padre
        nuevoNodo->padre = nodoAReemplazar->padre;
    }
}


//funcion para destruir un nodo en su totalidad
void destruirNodo(Nodo* nodo)
{
    nodo->izq = NULL;
    nodo->der = NULL;

    delete nodo;
}

//funcion para eliminar un nodo reestructurando el arbol
void eliminarNodo(Nodo* nodoEliminar)
{
    if (nodoEliminar->izq && nodoEliminar->der) //si tiene hijo derecho e izquierdo
    {
        Nodo* menor = minimo(nodoEliminar->der);
        nodoEliminar->dato = menor->dato;
        eliminarNodo(menor);
    }
    else if (nodoEliminar->izq) //si solo tiene hijo izquierdo
    {
        reemplazar(nodoEliminar, nodoEliminar->izq);
        destruirNodo(nodoEliminar);
    }
    else if (nodoEliminar->der) //si solo tiene hijo derecho
    {
        reemplazar(nodoEliminar, nodoEliminar->der);
        destruirNodo(nodoEliminar);
    }
    else //no tiene hijos
    {
        reemplazar(nodoEliminar, NULL);
        destruirNodo(nodoEliminar);
    }
}

//funcion que determina donde se elimina el nodo y lo elimina
void eliminar(Nodo* arbol, int n)
{
    if (arbol == NULL) //si el arbol esta vacio
    {
        return; //no se hace nada
    }
    else if (n < arbol->dato) //si el elemento es menor
    {
        eliminar(arbol->izq, n); //busca por la izquierda
    }
    else if (n > arbol->dato) // si el elemento es mayor
    {
        eliminar(arbol->der, n); //busca por la derecha
    }
    else //si ya encontraste el valor
    {
        eliminarNodo(arbol);
    }
}

//funcion para imprimir el arbol acostado
void mostrarArbol(Nodo* arbol, int cont)
{
    if (arbol == NULL) //si el arbol esta vacio
    {
        return;
    }
    else
    {
        mostrarArbol(arbol->der, cont + 1); // 1. ir a la derecha
        for (int i = 0; i < cont; i++)     // 2. imprimir espacios
        {
            cout << "    ";
        }
        cout << arbol->dato << endl;       // 3. imprimir el dato actual
        mostrarArbol(arbol->izq, cont + 1); // 4. ir a la izquierda
    }
}


void preOrden(Nodo* arbol)
{
    if (arbol == NULL)
    {
        return;
    }
    else
    {
        cout << arbol->dato << " - ";
        preOrden(arbol->izq);
        preOrden(arbol->der);
    }
}

void inOrden(Nodo* arbol)
{
    if (arbol == NULL)
    {
        return;
    }
    else
    {
        inOrden(arbol->izq);
        cout << arbol->dato << " - ";
        inOrden(arbol->der);
    }
}

void postOrden(Nodo* arbol)
{
    if (arbol == NULL)
    {
        return;
    }
    else
    {
        postOrden(arbol->izq);
        postOrden(arbol->der);
        cout << arbol->dato << " - ";
    }
}

//funcion para validar entradas
int validar(string mensajeNormal, string mensajeError)
{
    int valor;
    bool repetir = true;
    while (repetir)
    {
        cout << mensajeNormal << endl;
        cin >> valor;
        if (cin.fail() || cin.peek() != '\n')
        {
            cin.clear();
            cin.ignore(INT_MAX, '\n');
            cout << mensajeError << endl;
        }
        else
        {
            return valor;
            repetir = false;
        }
    }
    return 0;
}


int main()
{
    int dato, caso, contador = 0;

    bool run = true;
    cout << "========================================================================================================\n";
    cout << "- Este programa simula el comportamiento de Arbol Binario de Busqueda.\n";
    cout << "- Un Arbol Binario de Búsqueda es una estructura de datos donde cada nodo tiene como maximo dos hijos (izquierdo y derecho).\n";
    cout << "- El arbol se mantiene ordenado: los valores menores que un nodo van a su subarbol izquierdo y los mayores a su subarbol derecho.\n";
    cout << "========================================================================================================\n\n";

    while (run)
    {
        cout << "\t.:MENU:." << endl;
        cout << "1. Insertar un nuevo nodo" << endl;
        cout << "2. Mostrar el arbol completo" << endl;
        cout << "3. Buscar un elemento en el arbol" << endl;
        cout << "4. Recorrer arbol en PreOrden" << endl;
        cout << "5. Recorrer arbol en InOrden" << endl;
        cout << "6. Recorrer arbol en PostOrden" << endl;
        cout << "7. Eliminar un nodo del arbol" << endl;
        cout << "8. Salir" << endl;

        cout << "\n";

        caso = validar("Elija la opcion: ", "Ingrese una dato valido \n");

        switch (caso)
        {
            //insertar
        case 1:
            dato = validar("Digite un numero a insertar al Arbol Binario de Busqueda: ", "Ingrese un numero ENTERO\n");

            // Verificamos el valor que retorna la función
            if (insertarNodo(arbol, dato, NULL) == true)
            {
                cout << "\nElemento " << dato << " insertado correctamente." << endl;
            }
            else
            {
                cout << "\nEl elemento " << dato << " ya esta en el arbol. No se inserto." << endl;
            }
            system("pause");
            break;

            //mostrar
        case 2:
            if (arbol == NULL)
            {
                cout << "\nEl arbol esta vacio, inserte elementos para mostrarlos." << endl;
            }
            else
            {
                cout << "\nMostrando el arbol completo: \n\n";
                mostrarArbol(arbol, contador);
            }
            cout << "\n";
            system("pause");
            break;

            //buscar
        case 3:
            if (arbol == NULL)
            {
                cout << "\nEl arbol esta vacio, inserte elementos para buscar." << endl;
            }
            else
            {
                dato = validar("Digite el elemento a buscar en el Arbol Binario de Busqueda: ", "Ingrese un numero ENTERO\n");
                if (busqueda(arbol, dato) == true)
                {
                    cout << "\nElemento " << dato << " se encontro en el arbol.\n";
                }
                else
                {
                    cout << "\nElemento " << dato << " no se encontro en el arbol.\n";
                }
            }
            cout << "\n";
            system("pause");
            break;

            //preOrden
        case 4:
            if (arbol == NULL)
            {
                cout << "\nEl arbol esta vacio, inserte elementos para recorrer en PreOrden." << endl;
            }
            else
            {
                cout << "\nRecorrido en PreOrden: ";
                preOrden(arbol);
            }
            cout << "\n\n";
            system("pause");
            break;

            //inOrden
        case 5:
            if (arbol == NULL)
            {
                cout << "\nEl arbol esta vacio, inserte elementos para recorrer en InOrden." << endl;
            }
            else
            {
                cout << "\nRecorrido en InOrden: ";
                inOrden(arbol);
            }
            cout << "\n\n";
            system("pause");
            break;

            //postOrden
        case 6:
            if (arbol == NULL)
            {
                cout << "\nEl arbol esta vacio, inserte elementos para recorrer en PostOrden." << endl;
            }
            else
            {
                cout << "\n Recorrido en PostOrden: ";
                postOrden(arbol);
            }
            cout << "\n\n";
            system("pause");
            break;

            //eliminar
        case 7:
            if (arbol == NULL)
            {
                cout << "\nEl arbol esta vacio, inserte elementos para eliminar." << endl;
            }
            else
            {
                dato = validar("Digite el elemento a eliminar del Arbol Binario de Busqueda: ", "Ingrese un numero ENTERO\n");

                //verificamos que exista el dato
                if (busqueda(arbol, dato))
                {
                    eliminar(arbol, dato);
                    cout << "\nEl elemento " << dato << " ha sido eliminado correctamente." << endl;
                }
                else
                {
                    //si la búsqueda devuelve false, mostramos el mensaje.
                    cout << "\nEl elemento " << dato << " NO se encontro en el arbol." << endl;
                }
            }
            cout << "\n";
            system("pause");
            break;

            //salir
        case 8:
            cout << "Gracias por utilizar el programa." << endl;
            run = false;
            system("pause");
            break;

        default:
            cout << "Elija una opcion valida \n";
            system("pause");
            break;
        }
        system("cls");
    }
}