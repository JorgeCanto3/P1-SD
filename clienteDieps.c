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

   char request[15];
    printf("\nEscribe el tipo de petición (estado/viaje): ");
   scanf("%s", request);
   printf("\nPetición: %s\n", request);
   char buffer[BUF_SIZE];

   if (argc != 3) {
      puts ("\nModo de uso: ./File <direccion IP> <# puerto>");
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
   if (strcmp(request,"viaje")==0)
   {
      char placa[20];
      int costo;
      send(fd, request, strlen(request), 0);
      read(fd, buffer, BUF_SIZE);

      printf("\nDatos del viaje recibidos del servidor:\n");
      sscanf(buffer,"%s %d",placa, &costo);
      printf("'La placa del Vehiculo es: %s y su costo fue de: %d'.\n\n", placa, costo);
      sleep(rand() % 3);
      
      char conclusion[20];
      
      if (strncmp(buffer, "No hay Vehiculos", 6) != 0) {
        printf("Simulando trayecto...\n\n");
        sleep(rand() % 5+15 ); 

        char conclusion[] = "viaje_terminado";
        send(fd, conclusion, strlen(conclusion), 0);
        printf("Notificación de viaje terminado enviada al servidor.\n");
    }
      

    
   }
   else
   {
      send(fd, request, strlen(request), 0);
      read(fd, buffer, BUF_SIZE);
      long ganancia,viajes = 0;

      sscanf(buffer, "%ld %ld", &ganancia, &viajes);
      printf("\nEstos son los datos regresados por el servidor:\n");
      printf("'Ganancia: %ld, Viajes: %ld'.\n\n", ganancia, viajes); 
   }


  
   return 0;
}