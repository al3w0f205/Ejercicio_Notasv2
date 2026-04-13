#include <stdio.h>
#include <string.h>

int main (int argc, char *argv[]) {

    float cal[5][3][3]={0};
    char nombres[5][20];
    char asignaturas[3][20]={"Fisica","Quimica","Calculo"};

    float prom[5][3]={0};
    int opc = 0, opc2 = 0;
    int contE = 0;
    int selE = 0;

    do{
        printf("\nSeleccione una opcion:\n");
        printf("1. Registrar estudiante\n");
        printf("2. Registrar calificaciones\n");
        printf("3. Promedios por estudiante\n");
        printf("4. Promedios por asignatura\n");
        printf("5. Calificacion mas alta y baja por estudiante\n");
        printf("6. Calificacion mas alta y baja por asignatura\n");
        printf("7. Aprobados y reprobados por asignatura\n");
        printf(">> ");
        scanf("%d",&opc);

        switch (opc)
        {
        case 1:
            if (contE >= 5) {
                printf("Ya se registraron los 5 estudiantes permitidos.\n");
                break;
            }
            printf("------ Registro de Estudiantes ------\n");
            printf("Registre el nombre del estudiante %d: ", contE+1);
            getchar();
            fgets(nombres[contE], 20, stdin);
            nombres[contE][strcspn(nombres[contE], "\n")] = 0;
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
            for (int estudiante = 0; estudiante < contE; estudiante++)
            {
                printf("%d. %s\n", estudiante, nombres[estudiante]);
            }
            printf(">> ");
            scanf("%d", &selE);

            if (selE < 0 || selE >= contE) {
                printf("Estudiante no existente, verifique su seleccion.\n");
                break;
            }

            for (int asignatura = 0; asignatura < 3; asignatura++) { 
                prom[selE][asignatura] = 0;
            }

            printf("Ingrese las calificaciones de %s:\n", nombres[selE]);

            for (int asignatura = 0; asignatura < 3; asignatura++)
            {
                printf("  Asignatura: %s\n", asignaturas[asignatura]);
                for (int nota = 0; nota < 3; nota++)
                {
                    float calificacionIngresada = 0;
                    do {
                        printf("    Nota %d (0-10): ", nota+1);
                        scanf("%f", &calificacionIngresada);
                        if (calificacionIngresada < 0 || calificacionIngresada > 10) {
                            printf("    Nota invalida. Debe estar entre 0 y 10.\n");
                        }
                    } while (calificacionIngresada < 0.1 || calificacionIngresada > 10);

                    cal[selE][asignatura][nota] = calificacionIngresada;
                    prom[selE][asignatura] += cal[selE][asignatura][nota];
                }
                prom[selE][asignatura] /= 3;
            }
            printf("Calificaciones registradas.\n");
            break;

        case 3:
            if (contE == 0) {
                printf("No hay estudiantes registrados.\n");
                break;
            }
            printf("\n------ Promedios por estudiante ------\n");
            printf("%-20s %-10s %-10s %-10s %-10s\n",
                   "Nombre", asignaturas[0], asignaturas[1], asignaturas[2], "Promedio");
            printf("-------------------------------------------------------------\n");

            float promAux = 0;
            for (int estudiante = 0; estudiante < contE; estudiante++)
            {
                promAux = (prom[estudiante][0] + prom[estudiante][1] + prom[estudiante][2]) / 3;
                printf("%-20s %-10.2f %-10.2f %-10.2f %-10.2f\n",
                       nombres[estudiante], prom[estudiante][0], prom[estudiante][1], prom[estudiante][2], promAux);
            }
            break;

        case 4:
            if (contE == 0) {
                printf("No hay estudiantes registrados.\n")Ñ
                break;
            }
            printf("\n------ Promedios por asignatura ------\n");
            printf("%-10s %-12s\n", "Asignatura", "Promedio");
            printf("------------------------\n");

            float promAux2 = 0;
            for (int asignatura = 0; asignatura < 3; asignatura++)
            {
                promAux2 = 0;
                for (int estudiante = 0; estudiante < contE; estudiante++) {
                    promAux2 += prom[estudiante][asignatura];
                }
                promAux2 /= contE;
                printf("%-10s %-12.2f\n", asignaturas[asignatura], promAux2);
            }
            break;

        case 5:
            if (contE == 0) {
                printf("No hay estudiantes registrados.\n");
                break;
            }
            printf("\n------ Calificacion mas alta y baja por estudiante ------\n");
            printf("%-20s %-10s %-10s\n", "Nombre", "Alta", "Baja");
            printf("----------------------------------------\n");
            printf("hola");

            for (int estudiante = 0; estudiante < contE; estudiante++)
            {
                float alta = -1;
                float baja = 11;

                for (int asignatura = 0; asignatura < 3; asignatura++)
                {
                    for (int nota = 0; nota < 3; nota++)
                    {
                        if (cal[estudiante][asignatura][nota] > alta) {
                            alta = cal[estudiante][asignatura][nota];
                        }
                        if (cal[estudiante][asignatura][nota] < baja) {
                            baja = cal[estudiante][asignatura][nota];
                        }
                    }
                }
                printf("%-20s %-10.2f %-10.2f\n", nombres[estudiante], alta, baja);
            }
            break;

        case 6:
            if (contE == 0) {
                printf("No hay estudiantes registrados.\n");
                break;
            }
            printf("\n------ Calificacion mas alta y baja por asignatura ------\n");
            printf("%-10s %-10s %-10s\n", "Asignatura", "Alta", "Baja");
            printf("------------------------------\n");

            for (int asignatura = 0; asignatura < 3; asignatura++)
            {
                float alta = -1;
                float baja = 11;

                for (int estudiante = 0; estudiante < contE; estudiante++)
                {
                    for (int nota = 0; nota < 3; nota++)
                    {
                        if (cal[estudiante][asignatura][nota] > alta) {
                            alta = cal[estudiante][asignatura][nota];
                        }
                        if (cal[estudiante][asignatura][nota] < baja) {
                            baja = cal[estudiante][asignatura][nota];
                        }
                    }
                }
                printf("%-10s %-10.2f %-10.2f\n", asignaturas[asignatura], alta, baja);
            }
            break;

        case 7:
            if (contE == 0) {
                printf("No hay estudiantes registrados.\n");
                break;
            }
            printf("\n------ Aprobados y reprobados por asignatura ------\n");
            printf("%-10s %-12s %-12s\n", "Asignatura", "Aprobados", "Reprobados");
            printf("----------------------------------\n");

            for (int asignatura = 0; asignatura < 3; asignatura++)
            {
                int aprobados = 0;
                int reprobados = 0;

                for (int estudiante = 0; estudiante < contE; estudiante++)
                {
                    if (prom[estudiante][asignatura] >= 6) {
                        aprobados++;
                    } else {
                        reprobados++;
                    }
                }
                printf("%-10s %-12d %-12d\n", asignaturas[asignatura], aprobados, reprobados);
            }
            break;

        default:
            printf("Opcion invalida.\n");
            break;
        }

        printf("\nDesea seleccionar otra opcion? 1.Si / 2.No: ");
        scanf("%d",&opc2);

    }while(opc2==1);

    return 0;
}