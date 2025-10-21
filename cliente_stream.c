#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE   400

/* 
 *  sintaxis: cliente <direccion IP> <# puerto>
 */

int main (int argc, char *argv [])
{
   char request[50];
   char nombre[] = "Jorge";
   char grupo[] = "CG01";
   long matricula = 2212032830;

   char buffer[BUF_SIZE];

   if (argc != 3) {
      puts ("\nModo de uso: ./clienteClima <direccion IP> <# puerto>");
      exit(-1);
   } 

   /* 1. Creamos el socket */
   /*************************/
   printf("\nAbriendo el socket...\n");
   int fd = socket(AF_INET, SOCK_STREAM, 0);
   if (fd == -1)
      perror("\nError, no se pudo abrir el socket.\n\n");
   else 
      perror("\nSocket abierto.\n");


   /* 2. Configuramos el socket */
   /*****************************/
   perror("\nAsignando atributos al socket...\n");
   struct sockaddr_in serv;
   memset (&serv, 0, sizeof serv);
   serv.sin_family = AF_INET;
   /* inet_addr convierte de cadena de caracteres (formato puntado
    * "128.112.123.1") a
    * octetos.
    */
   serv.sin_addr.s_addr = inet_addr(argv[1]);

   /* htons convierte un entero largo en octetos cuyo orden entienden
    * las funciones de los sockets
    */
   serv.sin_port = htons(atoi(argv[2]));

   /* 3. Solicitamos la conexión al servidor */
   /******************************************/
   if (connect(fd, (struct sockaddr *) &serv, sizeof serv) < 0)
   {
      perror("\nNo se pudo realizar la conexión remota.\n");
      exit(-1);
   }

   
   /* 4. Realizamos la comunicación con el servidor */
   /************ read-send se invocan tantas veces queramos *****************/
   /*************************************************************************/    
   sprintf(request, " %s %ld %s", nombre, matricula, grupo);
   send(fd, request, strlen(request), 0);
   perror("\nLa petición fue enviada al servidor.\n\n"); 

   /* Leemos la respuesta del servidor  */
   read(fd, buffer, BUF_SIZE);

   printf("\nEstos son los datos regresados por el servidor:\n");
   printf("'%s'.\n\n", buffer); 
  
   return 0;
}

