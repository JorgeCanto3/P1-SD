   #include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdbool.h>


#define ETHSIZE   400
#define PORT 8001
#define MAX_ESPERA 5


int main ()
{
   char request[ETHSIZE];
   char datos_cliente[64];
   long  matricula ;
   char grupo_uea[16];


   
   /* 1. Creamos el socket */
   /*************************/
   perror("\nSe creará el socket...\n");
   // Socket para INTERNET, tipo Stream, y protocolo por omisión (el TCP).
   int socket_fd = socket(AF_INET, SOCK_STREAM, 0); 
   if (socket_fd == -1) {
      perror("\nerror, no se pudo crear el socket.\n");
      exit(-1);
   }
   else 
      perror("\nSocket creado.\n");


   /* 2. Configuramos el socket */
   /*****************************/
   perror("\nSe asignarán los atributos al socket...\n");
   
   struct sockaddr_in addr_serv;
   memset(&addr_serv, 0, sizeof addr_serv); // Se inican a 0 todos los campos de la estructura.
   addr_serv.sin_family = AF_INET;   // Internet
   addr_serv.sin_addr.s_addr = htonl(INADDR_ANY);  // La dirección IP mi computadora.
   addr_serv.sin_port = htons(PORT);               // El puerto designado por mí.

   
   int idb = bind(socket_fd, (struct sockaddr *) &addr_serv, sizeof addr_serv);
   if (idb < 0)
   perror("\nNo se asignaron los atributos.\n");
   else
   perror("\nSe asignaron los atributos.\n");
   
   
   /* 3. Indicar que el socket está listo para escuchar peticiones. */
   /********    Se invoca una vez al inicio               ***********/
   /*****************************************************************/
   if (listen(socket_fd, MAX_ESPERA) < 0) {
      perror("\nError al tratar de escuchar.\n");
      exit(-1);
   }
   
   
   /* 4. Esperar la solicitud de conexión de un nuevo cliente */
   /***********************************************************/
   printf("\nEsperando una conexión de un cliente en el puerto %d...\n", PORT);
   struct sockaddr_in addr_cliente;
   socklen_t addrLen = sizeof(addr_cliente);
   
   while (true)
   {
      
      
      int socket_nuevo_fd = accept(socket_fd, (struct sockaddr *) &addr_cliente,  &addrLen);
      if (socket_nuevo_fd < 0) {
         perror("\nError al aceptar la conexión del cliente.\n");
         exit(-1);
      }
      
      
      /* 5. Con la nueva conexión aceptada podemos comunicarnos con el cliente */
      /************ read-send se invocan tantas veces queramos *****************/
      /*************************************************************************/    
      int size_recv = read(socket_nuevo_fd, request, ETHSIZE);
      sscanf(request,"%s %ld %s",datos_cliente, &matricula, grupo_uea);
      printf("\nLa petición recibida fue: %s, %ld, %s.\n", datos_cliente,matricula,grupo_uea);
      
      /* Aqui enviamos los datos al cliente */
      sprintf(datos_cliente, "%s %ld %s", datos_cliente, matricula, grupo_uea);
      send(socket_nuevo_fd, datos_cliente, strlen(datos_cliente)+1, 0);
      
   }
   
   close(socket_fd);
   printf("\nYa envié los 5 mensajes al cliente. Adiós.\n\n"); 
   
   return 0;
}

