#include <string.h>     /* Función strlen() */
#include <fcntl.h>      /* Modos de apertura y función open()*/
#include <stdlib.h>
#include <stdio.h> 
#include <unistd.h>   
#include <sys/stat.h> 
#include <sys/types.h> 
#include <sys/wait.h>
#include <signal.h>
int finPrograma = 0;
int fp;
void funcionManejadorLecturaNumeros(int segnal){
    int bytesLeidos, numeroLeido;
    printf("\t El Servidor ha recibido la señal %d\n", segnal);
    if ((bytesLeidos= read(fp, &numeroLeido, sizeof(numeroLeido))) > 0){ //leemos el numero de la pipe
        printf("\t\t El Servidor ha leído el número %d de la pipe\n", numeroLeido);
    } else {
        printf("\t\t Error al leer de la pipe\n");
    }
}
void funcionManejadorFinPrograma(int segnal){
    printf("\t El Servidor ha recibido la señal %d\n", segnal);
    finPrograma=1;
}
 
int main(int argc, char *argv[]){
 
  /* Variables */
  int salida=0;
  int pid= getpid();
  struct stat estructura;
  const char *nombreArchivo = "PIPE";
  if (stat(nombreArchivo, &estructura) == -1) { // para comprobar si el archivo existe (podría ser un archivo normal))
        printf("La pipe '%s'  NO existe, voy a crearla.\n", nombreArchivo);
        if ((mkfifo ("PIPE",S_IFIFO|0666)==-1)){
           salida=-1;
        } else{
            printf("La pipe '%s' se ha creado con éxito.\n", nombreArchivo);
        }
  } else {
        if (!S_ISFIFO(estructura.st_mode)) {
            printf("Error: '%s' existe pero no es una pipe.\n", nombreArchivo);
            salida=-1;
        } else{
            printf("La pipe '%s' ya existe.\n", nombreArchivo);
        }
 } 
 if (salida==0){
    printf(" con PID: %d.\n", getpid());
    fp = open(nombreArchivo, 1); // se bloquea hasta que otro proceso abra la pipe para lectura
    printf("Se abre la pipe '%s' para escritura.\n", nombreArchivo);
    if (fp==-1){
      printf("Error en apertura de la pipe en modo escritura");
      salida = -1;
    } else {
        signal(SIGUSR1, funcionManejadorLecturaNumeros); //asignamos la función manejadora de la señal SIGUSR1
        signal(SIGUSR2, funcionManejadorFinPrograma); //asignamos la función manejadora de la señal SIGUSR2
        write(fp, &pid, sizeof(pid)); //se envía el pid del proceso a través de la pipe
                                      //lo necesita el cliente para enviarle señales al servidor
        close(fp); //cerramos la pipe para escritura
        fp = open(nombreArchivo, 0); // se bloquea hasta que otro proceso abra la pipe para escritura
        if (fp==-1){
            printf("Error en apertura de la pipe en modo lectura");
            salida = -1;
        } else {
            while(!finPrograma){
                printf("\t El Servidor está esperando una señal...\n");
                pause(); //espera a que el proceso padre le envíe una señal para leer de la pipe o finalizar el programa
            }  
        }
      }
      close(fp);   
    }
    printf("\nFin del programa Servidor......\n");
    return salida; 
}  
 