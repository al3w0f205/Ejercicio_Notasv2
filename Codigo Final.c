#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {

    float cal[5][3][3] = {0};
    char nombres[5][20];
    char asignaturas[3][20] = {"Fisica", "Quimica", "Calculo"};

    float prom[5][3] = {0};
    int opc = 0, opc2 = 0;
    int contE = 0;
    int selE = 0;

    do {
        printf("\nSeleccione una opcion:\n");
        printf("1. Registrar estudiante\n");
        printf("2. Registrar calificaciones\n");
        printf("3. Promedios por estudiante\n");
        printf("4. Promedios por asignatura\n");
        printf("5. Calificacion mas alta y baja por estudiante\n");
        printf("6. Calificacion mas alta y baja por asignatura\n");
        printf("7. Aprobados y reprobados por asignatura\n");
        printf(">> ");
        scanf("%d", &opc);

        switch (opc)
        {
        case 1:
            if (contE >= 5) {
                printf("Ya se registraron los 5 estudiantes permitidos.\n");
                break;
            }
            printf("------ Registro de Estudiantes ------\n");
            printf("Registre el nombre del estudiante %d: ", contE + 1);
            getchar();
            fgets(nombres[contE], 20, stdin);
            contE++;
            printf("Estudiante registrado correctamente.\n");
            break;

        case 2:
            if (contE == 0) {
                printf("No hay estudiantes registrados. Use la opcion 1 primero.\n");
                break;
            }
            printf("------ Registro de Calificaciones ------\n");
            printf("Seleccione el estudiante:\n");
            for (int e = 0; e < contE; e++)
                printf("%d. %s\n", e, nombres[e]);
            printf(">> ");
            scanf("%d", &selE);

            if (selE < 0 || selE >= contE) {
                printf("Estudiante no existente, verifique su seleccion.\n");
                break;
            }

            for (int a = 0; a < 3; a++) prom[selE][a] = 0;

            printf("Ingrese las calificaciones de %s:\n", nombres[selE]);
            for (int a = 0; a < 3; a++) {
                printf("  Asignatura: %s\n", asignaturas[a]);
                for (int n = 0; n < 3; n++) {
                    float calificacionIngresada = 0;
                    do {
                        printf("    Nota %d (0-10): ", n + 1);
                        scanf("%f", &calificacionIngresada);
                        if (calificacionIngresada < 0 || calificacionIngresada > 10)
                            printf("    Nota invalida. Debe estar entre 0 y 10.\n");
                    } while (calificacionIngresada < 0.1 || calificacionIngresada > 10);

                    cal[selE][a][n] = calificacionIngresada;
                    prom[selE][a] += calificacionIngresada;
                }
                prom[selE][a] /= 3;
            }
            printf("Calificaciones registradas.\n");
            break;

        case 3:
            if (contE == 0) {
                printf("No hay estudiantes registrados.\n");
                break;
            }
            printf("\n------ Promedios por estudiante ------\n");
            printf("| %-18s | %-8s | %-8s | %-8s | %-8s |\n",
                   "Nombre", asignaturas[0], asignaturas[1], asignaturas[2], "Promedio");
            for (int e = 0; e < contE; e++) {
                float promAux = (prom[e][0] + prom[e][1] + prom[e][2]) / 3;
                printf("| %-18s | %-8.2f | %-8.2f | %-8.2f | %-8.2f |\n",
                       nombres[e], prom[e][0], prom[e][1], prom[e][2], promAux);
            }
            break;

        case 4:
            if (contE == 0) {
                printf("No hay estudiantes registrados.\n");
                break;
            }
            printf("\n------ Promedios por asignatura ------\n");
            printf("| %-10s | %-10s |\n", "Asignatura", "Promedio");
            for (int a = 0; a < 3; a++) {
                float promAux = 0;
                for (int e = 0; e < contE; e++)
                    promAux += prom[e][a];
                promAux /= contE;
                printf("| %-10s | %-10.2f |\n", asignaturas[a], promAux);
            }
            break;

        case 5:
            if (contE == 0) {
                printf("No hay estudiantes registrados.\n");
                break;
            }
            printf("\n------ Calificacion mas alta y baja por estudiante ------\n");
            printf("| %-18s | %-8s | %-8s |\n", "Nombre", "Alta", "Baja");
            for (int e = 0; e < contE; e++) {
                float alta = cal[e][0][0], baja = cal[e][0][0];
                for (int a = 0; a < 3; a++)
                    for (int n = 0; n < 3; n++) {
                        if (cal[e][a][n] > alta) alta = cal[e][a][n];
                        if (cal[e][a][n] < baja) baja = cal[e][a][n];
                    }
                printf("| %-18s | %-8.2f | %-8.2f |\n", nombres[e], alta, baja);
            }
            break;

        case 6:
            if (contE == 0) {
                printf("No hay estudiantes registrados.\n");
                break;
            }
            printf("\n------ Calificacion mas alta y baja por asignatura ------\n");
            printf("| %-10s | %-8s | %-8s |\n", "Asignatura", "Alta", "Baja");
            for (int a = 0; a < 3; a++) {
                float alta = cal[0][a][0], baja = cal[0][a][0];
                for (int e = 0; e < contE; e++)
                    for (int n = 0; n < 3; n++) {
                        if (cal[e][a][n] > alta) alta = cal[e][a][n];
                        if (cal[e][a][n] < baja) baja = cal[e][a][n];
                    }
                printf("| %-10s | %-8.2f | %-8.2f |\n", asignaturas[a], alta, baja);
            }
            break;

        case 7:
            if (contE == 0) {
                printf("No hay estudiantes registrados.\n");
                break;
            }
            printf("\n------ Aprobados y reprobados por asignatura ------\n");
            printf("| %-10s | %-10s | %-10s |\n", "Asignatura", "Aprobados", "Reprobados");
            for (int a = 0; a < 3; a++) {
                int aprobados = 0, reprobados = 0;
                for (int e = 0; e < contE; e++) {
                    if (prom[e][a] >= 6) aprobados++;
                    else reprobados++;
                }
                printf("| %-10s | %-10d | %-10d |\n", asignaturas[a], aprobados, reprobados);
            }
            break;

        default:
            printf("Opcion invalida.\n");
            break;
        }

        printf("\nDesea seleccionar otra opcion? 1.Si / 2.No: ");
        scanf("%d", &opc2);

    } while (opc2 == 1);

    return 0;
}