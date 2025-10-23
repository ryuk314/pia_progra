#ifndef ARCHIVO_H
#define ARCHIVO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#include <conio.h>
#include <time.h>

#define MAX 100

//structuras
//cliente
typedef struct {
    int clave;
    char nombre[50];
    int dia, mes, anio;
    char telefono[11];
    char correo[50];
    char calle[30];
    int numero;
    char colonia[30];
    char municipio[30];
    char estado[30];
    int activo; // 1 = activo, 0 = borrado
} Cliente;

//empleados
typedef struct {
    int clave;
    char nombre[50];
    char puesto[20];
    int dia, mes, anio;
    char telefono[11];
    char correo[50];
    char calle[30];
    int numero;
    char colonia[30];
    char municipio[30];
    char estado[30];
    int activo;
} Empleado;

//servicio
typedef struct {
    int clave;
    char descripcion[50];
    float precio;
    int duracionHoras;
    int duracionMinutos;
    int activo;
} Servicio;

//agenda
typedef struct {
    int claveCliente;
    int claveEmpleado;
    int claveServicio;
    int dia, mes, anio;
    int hora, minutos;
    char estatus[15]; // "programado", "realizado", "cancelado"
    int activo;
} Cita;

void agregarCliente(FILE *archivo, Cliente *clientes);
void consultarCliente(FILE *archivo, Cliente *clientes);
void modificarCliente(FILE *archivo, Cliente *clientes);
void borrarCliente(FILE *archivo, Cliente *clientes);

void agendarCita(FILE *archivoAgenda, Cliente *clientes, Empleado *empleados, Servicio *servicios);
void consultarCita(FILE *archivoAgenda, Cliente *clientes, Empleado *empleados, Servicio *servicios);
void modificarCita(FILE *archivoAgenda);
void borrarCita(FILE *archivoAgenda);

void reporteEmpleadosPorPuesto(FILE *archivo);
void reporteCitasPorEstatus(FILE *archivoAgenda);
void reporteCitasPorFecha(FILE *archivoAgenda);
void ventasPorFecha(FILE *archivoAgenda, FILE *archivoServicios);
void generarArchivoTextoClientes(FILE *archivoClientes);
void generarArchivoTextoEmpleados(FILE *archivoEmpleados);
void mostrarArchivoTexto(const char *nombreArchivo);


// Funciones utilitarias
void errorMensaje(const char *);
void imprimirRojo(const char *);
int validarTelefono(const char *);
int validarCorreo(const char *);
int validarFecha(int d, int m, int a);

#endif


