#include "lib_proto.h"

int main() {
	int opcion;
	
    FILE *archivoClientes = fopen("clientes.dat", "rb+");
    if (!archivoClientes) archivoClientes = fopen("clientes.dat", "wb+");

    // Igual con los demás archivos

    Cliente clientes[MAX] = {0};
    Empleado empleados[MAX] = {0};
    Servicio servicios[MAX] = {0};
    Cita agenda[MAX] = {0};


    do {
        printf("\n1) Clientes\n2) Empleados\n3) Servicios\n4) Agenda\n5) Reportes\n6) Salir\nOpción: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1: menuClientes(archivoClientes, clientes); break;
            case 2: menuEmpleados(archivoEmpleados, empleados); break;
            case 3: menuServicios(archivoServicios, servicios); break;
            case 4: menuAgenda(archivoAgenda, clientes, empleados, servicios); break;
            case 5: menuReportes(...); break;
            case 6: break;
            default: errorMensaje("Opción no válida. Intente de nuevo.");
        }
    } while (opcion != 6);

    fclose(archivoClientes);
    fclose(archivoEmpleados);
    fclose(archivoServicios);
    fclose(archivoAgenda);

}

