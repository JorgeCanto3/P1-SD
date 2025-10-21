#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdbool.h>
#include <time.h>

#define ETHSIZE   400
#define PORT 7001
#define MAX_ESPERA 5
#define NUM_AUTOS 6

typedef struct
{
    char placas[7];
    bool disponible;
}Uber;


Uber ubers[NUM_AUTOS] = {
    {"ABC123", true},
    {"DEF456", true},
    {"GHI789", true},
    {"JKL012", true},
    {"MNO345", true},
    {"VFD876", true},
};



int main ()
{
    srand(time(NULL));
   char request[ETHSIZE];
   char datos_cliente[ETHSIZE] = "Cloudy with a chance of meatballs";
    char estado[10];
    char viaje[20];
    long ganancia = 0;
    int i = 0;
    long totalViajes = 0;

    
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


   while (1)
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
        if (size_recv > 0) {
            request[size_recv] = '\0';    // terminador nulo
        }

            if (strcmp(request,"estado")==0){
                printf("\nSolicitud de estado recibida.\n");
                sprintf(estado, "%ld %ld", ganancia, totalViajes);
                send(socket_nuevo_fd, estado, strlen(datos_cliente)+1, 0);
            }

            if (strcmp(request,"viaje")==0){

                printf("\nSolicitud de viaje recibida.\n");
                bool viaje_encontrado = false;

                while (!viaje_encontrado && i<NUM_AUTOS)
                {
                    if (ubers[i].disponible)
                    {
                        int costo = rand() % 100 + 50;
                        sprintf(viaje, "%s %d %d", ubers[i].placas, costo, i);
                        ubers[i].disponible=false;
                        send(socket_nuevo_fd, viaje, strlen(viaje)+1, 0);
                        viaje_encontrado = true;
                        ganancia += costo;
                        totalViajes++;
                    }
                    i++;
                }

                int size_recv = read(socket_nuevo_fd, request, ETHSIZE);

                if (!viaje_encontrado){
                    strcpy(viaje, "No hay conductores");
                    send(socket_nuevo_fd, viaje, strlen(viaje)+1, 0);
                }
            }

            if (strcmp(request,"viaje_terminado")==0){
                printf("\nNotificación de viaje terminado recibida.\n");
                read(socket_nuevo_fd, datos_cliente, ETHSIZE);
                char placa_Temp[7];
                int costo_Temp= 0;
                int index_Free = 0;

                sscanf(datos_cliente, "%s %d %d", placa_Temp, &costo_Temp,&i);
                ubers[index_Free].disponible=true;
                i--;
            }

            printf("\nIp del cliente: %s\n", inet_ntoa(addr_cliente.sin_addr));
            printf("\nLa petición recibida fue: %s.\n", request);
            close(socket_nuevo_fd);  // Cerramos la conexión con el cliente.
    }
    



   return 0;
}