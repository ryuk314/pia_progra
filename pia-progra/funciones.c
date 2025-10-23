#include "lib_proto.h"

//Función de menú principal
void menuPrincipal(FILE *fEmpleados, FILE *fCitas) {
    char opcion;
    do {
        printf("\nMenu principal:\n");
        printf("A: Agregar registros\n");
        printf("C: Consultar registros\n");
        printf("M: Modificar registros\n");
        printf("D: Borrar registros\n");
        printf("S: Salir\n");
        printf("Seleccione una opción: ");
        scanf(" %c", &opcion);

        switch (opcion) {
            case 'A': agregarEmpleado(fEmpleados); break;
            case 'C': consultarEmpleados(fEmpleados); break;
            case 'M': modificarEmpleado(fEmpleados); break;
            case 'D': borrarEmpleado(fEmpleados); break;
            case 'S': printf("Saliendo...\n"); break;
            case '5': subMenuReportes(fEmpleados, fCitas); break;
            default:
                printf(ROJO BEEP "Opción inválida.\n" RESET);
        }
    } while (opcion != 'S');
}

//Agregar registro
void agregarEmpleado(FILE *f) {
    Empleado e;
    char otro = 'S';

    fseek(f, 0, SEEK_END);

    while (otro == 'S' || otro == 's') {
        printf("Ingrese ID: ");
        scanf("%d", &e.id);
        printf("Nombre: ");
        scanf(" %[^\n]", e.nombre);
        printf("Puesto: ");
        scanf(" %[^\n]", e.puesto);
        e.activo = 1;

        fwrite(&e, sizeof(Empleado), 1, f);
        printf("Registro agregado exitosamente.\n");

        printf("¿Desea agregar otro? (S/N): ");
        scanf(" %c", &otro);
    }
}

//Submenú de reportes
void subMenuReportes(FILE *fEmpleados, FILE *fCitas) {
    char opcion;
    do {
        printf("\nReportes:\n");
        printf("a) Listado de empleados por puesto\n");
        printf("b) Lista de citas por estatus\n");
        printf("c) Listado de citas por fecha\n");
        printf("d) Ventas por fecha\n");
        printf("e) Generar archivo de clientes\n");
        printf("f) Generar archivo de empleados\n");
        printf("g) Mostrar archivo\n");
        printf("h) Salir\n");
        printf("Opción: ");
        scanf(" %c", &opcion);

        if (opcion < 'a' || opcion > 'h') {
            printf(ROJO BEEP "Opción inválida.\n" RESET);
            continue;
        }

        switch(opcion) {
            case 'a': /* llamada función reporte por puesto */ break;
            case 'b': /* reporte por estatus */ break;
            case 'c': /* reporte por fecha */ break;
            case 'd': /* ventas por fecha */ break;
            case 'e': /* generar archivo clientes */ break;
            case 'f': /* generar archivo empleados */ break;
            case 'g': /* mostrar archivo */ break;
            case 'h': printf("Regresando al menú principal...\n"); break;
        }

    } while (opcion != 'h');
}

//consultarEmpleados
void consultarEmpleados(FILE *f) {
    char opcion;
    char continuar = 'S';

    while (continuar == 'S' || continuar == 's') {
        printf("\nConsultar empleados por:\n");
        printf("1) ID\n");
        printf("2) Nombre\n");
        printf("Seleccione una opción: ");
        scanf(" %c", &opcion);

        int encontrado = 0;
        Empleado e;
        rewind(f); // Volver al inicio del archivo

        if (opcion == '1') {
            int idBuscar;
            printf("Ingrese el ID del empleado: ");
            scanf("%d", &idBuscar);

            while (fread(&e, sizeof(Empleado), 1, f)) {
                if (e.activo == 1 && e.id == idBuscar) {
                    printf("\n%-5s %-20s %-20s\n", "ID", "Nombre", "Puesto");
                    printf("%-5d %-20s %-20s\n", e.id, e.nombre, e.puesto);
                    encontrado = 1;
                    break;
                }
            }

        } else if (opcion == '2') {
            char nombreBuscar[50];
            printf("Ingrese el nombre (o parte del nombre): ");
            scanf(" %[^\n]", nombreBuscar);

            printf("\n%-5s %-20s %-20s\n", "ID", "Nombre", "Puesto");

            while (fread(&e, sizeof(Empleado), 1, f)) {
                if (e.activo == 1 && strstr(e.nombre, nombreBuscar) != NULL) {
                    printf("%-5d %-20s %-20s\n", e.id, e.nombre, e.puesto);
                    encontrado = 1;
                }
            }

        } else {
            printf(ROJO BEEP "Opción inválida.\n" RESET);
        }

        if (!encontrado) {
            printf(ROJO BEEP "No se encontraron registros.\n" RESET);
        }

        printf("\n¿Desea consultar otro registro? (S/N): ");
        scanf(" %c", &continuar);
    }
}
//Validaciones y Colores
void errorMensaje(const char *mensaje) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12); // Rojo
    printf("\a%s\n", mensaje); // \a es beep
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7); // Restaurar color
}

