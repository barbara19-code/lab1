#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include "arraylist.h"
#include "stack.h"

//#include "exercises.h"

//Funciones auxiliares que puedes utilizar para debuggear tus ejercicios
//NO MODIFICAR
void imprime_lista(List *L) {
   int *dato;
   dato = (int*)first(L);
   printf("[");
   while(dato != NULL) {
      printf("%d ", *dato);
      dato = (int*)next(L);
   }
   printf("]\n");

}

//Ojo que la pila se vacía al imprimir y se imprime en orden inverso
//NO MODIFICAR
void imprime_y_vacia_pila(Stack *P) {
   void *dato;
   printf("[");
   while((dato = pop(P)) != NULL) {
      printf("%d ", *(int*)dato);
   }
   printf("]\n");
}

/* 
Ejercicio 1.
Crea una Lista y agrega punteros a elementos del 1 al 10.
Recuerda que la lista almacena punteros, por lo que
debes reservar memoria para cada elemento que agregues.
Al finalizar retorna la lista creada.
*/

List* crea_lista() {
   List* L = create_list();

   if(L == NULL) return NULL;
   
   for(int i = 1; i <= 10; i++){
      int* numero;
      numero = (int*) malloc(sizeof(int));

      if(numero != NULL){
         *numero = i;
         pushBack(L,numero);
      }      
   }
   return L;
}

/*
Ejercicio 2.
Crea una función que reciba una lista de enteros (int*) y 
retorne la suma de sus elementos.
*/
int sumaLista(List *L) {       //ya esta con elemento, ej: [4][7][2][5]
   if(L == NULL) return 0;
   int suma = 0;

   int* datos = first(L);

   while(datos != NULL){
      suma += *datos;
      datos = next(L);
   }
   return suma;
}

/*
Ejercicio 3.
Crea una función que reciba una lista de punteros a int (int*) y
un entero elem. La función debe eliminar todos los elementos 
de la lista que sean iguales a elem.
Asume que popCurrent luego de eliminar un elemento se
posiciona en el elemento anterior.
*/

void eliminaElementos(List*L, int elem){
   if(L == NULL)return;

   int *dato = first(L);

   while(dato != NULL){
      if(elem == *dato){
         int* guardar = popCurrent(L); //se hace otro puntero auxiliar para no contaminar el puntero de                                          recorrido "dato"
         free(guardar);
      }
      dato = next(L);
   }
}

/*
Ejercicio 4.
La función copia los punteros de la pila P1 en la pila P2.
El orden de ambas pilas se debe mantener.
Puedes usar una pila auxiliar.
*/

void copia_pila(Stack* P1, Stack* P2) {
   if(P1 == NULL || P2 == NULL)return;

   Stack *PunteroAuxiliar = create_stack();
   
   void *dato = pop(P1);

   while(dato != NULL){            
      push(PunteroAuxiliar, dato); //inserta nuevo elemento a la pila nueva(la auxiliar)
      dato = pop(P1);              //elimina primero elemento
   }

   dato = pop(PunteroAuxiliar);
   while(dato != NULL){
      push(P2, dato);
      push(P1, dato);
      dato = pop(PunteroAuxiliar);
   }
   
}

/*
Ejercicio 5.
La función verifica si la cadena de entrada tiene sus 
paraéntesis balanceados. Retorna 1 si están balanceados,
0 en caso contrario.
*/

int parentesisBalanceados(char *cadena) {
   if(cadena == NULL)return 0;
   
   Stack *pilaVacia = create_stack();
   if(pilaVacia == NULL) return 0;

   for(int i = 0; cadena[i] != '\0';i++){
      char c = cadena[i];

      if(c == '(' || c == '[' || c == '{'){
         char *punteroCar = (char*) malloc(sizeof(char));

         if(punteroCar == NULL)return 0;

         *punteroCar = c;
         push(pilaVacia, punteroCar);
      }
      else if(c == ')' || c == ']' || c == '}'){
         char *punteroTope = (char*) malloc(sizeof(char));

         if(punteroTope == NULL)return 0;

         char apertura = *punteroTope;
         free(punteroTope);

         if((c == ')' && apertura != '(') || (c == ']' && apertura != '[') || (c == '}' && apertura != '{')){
            while((punteroTope = (char*) pop(pilaVacia)) != NULL){
               free(punteroTope);
            }
            return 0;
         }  
      }  
   }

   char *punteroTope = (char*) pop(pilaVacia);

   if(punteroTope == NULL){
      return 1;
   }else{
      free(punteroTope);

      while((punteroTope = (char*) pop(pilaVacia)) != NULL){
         free(punteroTope);
      }
      return 0;
   }
   
}

