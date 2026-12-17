#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
int main(){
    int salida=0;
    int fp;
    const char *nombreArchivo = "PIPE";
    int pidServidor;
    struct stat estructura;
    printf("Cliente con PID: %d.\n", getpid());
    if (stat(nombreArchivo, &estructura) == -1) { // para comprobar si el archivo existe (podría ser un archivo normal))
        printf("La pipe '%s'  NO existe, voy a crearla.\n", nombreArchivo);
        if ((mkfifo (nombreArchivo,S_IFIFO|0666)==-1)){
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
        //hemos de recibir el pid del servidor para enviarle señales
        fp = open(nombreArchivo,0); // se bloquea hasta que otro proceso abra la pipe para escritura    
         if (fp ==-1){
            printf("Error al abrir la pipe pipe '%s' para lectura.\n", nombreArchivo);
            salida=-1;
        }else {
            printf("Se lee el pid del servidor en la pipe....\n");
            read(fp, &pidServidor, sizeof(pidServidor));
            printf("Pid del servidor recibido: %d.\n", pidServidor);
            close(fp);
            //abrimos para escritura para escribir datos en la pipe
            fp = open(nombreArchivo,1); // se bloquea hasta que otro proceso abra la pipe para lectura
            if (fp ==-1){
                printf("Error al abrir la pipe pipe '%s' para escritura.\n", nombreArchivo);
                salida=-1;
            }else {
                for (int i=1; i<=10; i++){
                    printf("Se envía el número %d al servidor a través de la pipe....\n", i);
                    write(fp,&i,sizeof(i));
                    kill(pidServidor, SIGUSR1); //enviamos señal al servidor para que lea de la pipe
                    sleep(1);
                }
                kill(pidServidor, SIGUSR2); //enviamos señal al servidor para que finalice el programa
                close(fp);  
            }
        }

    }
    printf("\nFin del programa Cliente......\n");
    return salida;
    
}