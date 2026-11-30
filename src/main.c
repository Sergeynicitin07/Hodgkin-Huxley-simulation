#include <stdio.h>
#include "struct.h"
#include "methods.h"
#include "model.h"
#include <string.h>
#include <stdlib.h>
#include "great_app_test.h"
#include "rubbish.h"
#include <time.h>



void justice (Ignominious *lord) {
    // 27.09.2026 - the new project
    char beckett[256];
    int i = 0;
    double current_data;
    int index = 0;
    FILE *f = fopen("a1t18.csv", "r");
    // r - read data
    if (f == NULL) {
        printf("EXCUSE ME, SIR. YOU MIGHT REPEAT YOUR EXECUTION TOMORROW.");
        return;
    }
    if (fgets(beckett, sizeof(beckett), f) == NULL) {
        printf("You must keep a grip on your impulses.\n");
        fclose(f);
        return;
    }
    // мы передвигаем позицию чтения файла с первой строки, где нету чисел на вторую, где впервые появляются числовые данные.
    double v_data;
    while (i < lord->n && fscanf(f, "%lf, %lf", &v_data, &current_data) == 2) {

        if (index >= 175000 && index <= 235000)
        {


            lord->ignominious_time[i] =
                    (index - 125000) * 0.008;

            lord->ignominious_voltage[i] =
                    v_data * 100.0;

            lord->ignominious_current[i] =
                    current_data * 5.0;

            i++;
        }
        index++;
    }
    lord->n = i;
    fclose(f);


}



void the_death_from_above(
        Ignominious *lord,
        double h,
        Params *p,
        int *global,
        Solver *solver,
        double x1[4],
        double t0,
        double t_end,
        int *talon,
        double *c
) {


    int step = (int)(0.02 / h);
    int count = 0;
    double vatoadmin = 0.0;

    int i = 3000;

    double c_ = *c;
    double sum_1 = 0.0; // ...
    double sum_2 = 0.0; // сумма квадратов разницы двух напряжений
    double sum_r_2 = 0.0; // сумма квадратов невязки
    double r = 0.0;
    double a;
    (*talon) = 0;
    while (t0 < t_end) {
        {
            if (t0 >= 60.0) {
                if (count % step == 0) {
                    a = (x1[0] + lord->ignominious_voltage[i]);
                    i ++;
                    sum_1 += a;
                    sum_2 += a * a;
                    r = a + c_;
                    sum_r_2 += r * r; // сумма квадратов невязок вводимого c
                    vatoadmin += 1.0;
                    (*talon)++;
                }
                count ++;


            }



            rk4(solver, x1, h, f, p, global);
            t0 += h;
        }
    }

    double s;

    *c = - sum_1 / vatoadmin;
    double sum_r_2_new = sum_2 - (sum_1 * sum_1) / vatoadmin; // сумма квадратов невязок нового параметра c
    printf("c_old: %.15le Sum of Squared Errors old: %.15le\n", c_, sum_r_2);
    printf("c_new: %.15le Sum of Squared Errors new:%.15le\n", *c, sum_r_2_new);
    FILE *file = fopen("parameters.txt", "w");
    if (file != NULL) {
        fprintf(file, "%.15le\n", *c);
        fclose(file);
    }
}



int solve_10x10(double A[10][10], double b[10], double delta[10]) {


    double L[10][10] = {{0.0}};
    double y[10] = {0.0};






    for (int i = 0; i < 10; i++) {

        for (int j = 0; j <= i; j++) {

            double sum = A[i][j];

            for (int k = 0; k < j; k++) {
                sum -= L[i][k] * L[j][k];
            }

            if (i == j) {


                L[i][j] = sqrt(sum);

            } else {


                L[i][j] = sum / L[j][j];
            }
        }
    }


    for (int i = 0; i < 10; i++) {

        double sum = b[i];

        for (int j = 0; j < i; j++) {
            sum -= L[i][j] * y[j];
        }


        y[i] = sum / L[i][i];
    }


    for (int i = 9; i >= 0; i--) {





        double sum = y[i];


        for (int j = i + 1; j < 10; j++) {
            sum -= L[j][i] * delta[j];
        }





        delta[i] = sum / L[i][i];
    }

    return 1;
}



int main(int argc, char *argv[]) {


    // int independence = 125001;
    int independence = 250001;
    Ignominious *lord = lord_structure(independence);


    int n = 4;
    clock_t start = clock();
    double time_limit = 2.0;
    Solver *solver = solver_unit(n);
    solver->Atol[0] = 1e-15;
    solver->Atol[1] = 1e-15;
    solver->Atol[2] = 1e-15;
    solver->Atol[3] = 1e-15;

    solver->Rtol[0] = 1e-1;
    solver->Rtol[1] = 1e-1;
    solver->Rtol[2] = 1e-1;
    solver->Rtol[3] = 1e-15;


    int gift = 130;
    Params p;
    p.ladder = 0;

    double h = 1e-3;
    double t = 0.0;
    double t_end = 1000.0;
    char method[20] = "rk4";
    int use_calculus = 2;
    p.Iext = 0.003666281829 * 5;

    if (argc > 1)
        use_calculus = atoi(argv[1]); // 1 = calculus режим
    double hk = 1e-1;
    double tol = 1e-1;
    int dim = 4;
    double c = 5.050330493860655e+01;

    double as = 1e-10;
    if (use_calculus == 1 || use_calculus == 0) {
        if (argc > 2)
            strcpy(method, argv[2]);

        if (argc > 3)
            p.Iext = -atof(argv[3]);

        if (argc > 4)
            t_end = atof(argv[4]);

        if (argc > 5)
            h = atof(argv[5]);
        if (argc > 6)
            tol = atof(argv[6]);
        if (argc > 7)
            as = atof(argv[7]);
    }
    int count_N_T = 0;
    p.not_today[0] = 0;
    for (int i = 0; i < 10; i++) {

        (p.not_today[i] = i);
    }
    if (use_calculus == 2) {
        /*

        p.not_today_count = 0;


        for (int arg = 2; arg < argc; arg++) {

            if (strcmp(argv[arg], "c") == 0) {
                p.not_today[p.not_today_count++] = 0;
            } else if (strcmp(argv[arg], "gNa") == 0) {
                p.not_today[p.not_today_count++] = 1;
                count_N_T++;
            } else if (strcmp(argv[arg], "gK") == 0) {
                p.not_today[p.not_today_count++] = 2;
                count_N_T++;
            } else if (strcmp(argv[arg], "gL") == 0) {
                p.not_today[p.not_today_count++] = 3;
                count_N_T++;
            } else if (strcmp(argv[arg], "VNa") == 0) {
                p.not_today[p.not_today_count++] = 4;
                count_N_T++;
            } else if (strcmp(argv[arg], "VK") == 0) {
                p.not_today[p.not_today_count++] = 5;
                count_N_T++;
            } else if (strcmp(argv[arg], "VL") == 0) {
                p.not_today[p.not_today_count++] = 6;
                count_N_T++;
            } else if (strcmp(argv[arg], "sn") == 0) {
                p.not_today[p.not_today_count++] = 7;
                count_N_T++;
            } else if (strcmp(argv[arg], "sm") == 0) {
                p.not_today[p.not_today_count++] = 8;
                count_N_T++;
            } else if (strcmp(argv[arg], "sh") == 0) {
                p.not_today[p.not_today_count++] = 9;
                count_N_T++;
            }
        }

        if (p.not_today_count == 0) {
            p.not_today_count = 10;
            count_N_T = 9;

            for (int i = 0; i < 10; i++)
                p.not_today[i] = i;
        }

        dim = 4 + count_N_T * 4;
    }*/


    if (argc > 2)
        c = atof(argv[2]);

    if (argc > 3)
        gNa = atof(argv[3]);

    if (argc > 4)
        gK = atof(argv[4]);

    if (argc > 5)
        gL = atof(argv[5]);

    if (argc > 6)
        VNa = atof(argv[6]);
    if (argc > 7)
        VK = atof(argv[7]);
    if (argc > 8)
        VL = atof(argv[8]);

    if (argc > 9)
        sn = atof(argv[9]);
    if (argc > 10)
        sm = atof(argv[10]);
    if (argc > 11)
        sh = atof(argv[11]);


    p.not_today_count = 0;

    for (int arg = 12; arg < argc; arg++) {

        if (strcmp(argv[arg], "c") == 0) {
            p.not_today[p.not_today_count++] = 0;
        }
        else if (strcmp(argv[arg], "gNa") == 0) {
            p.not_today[p.not_today_count++] = 1;
            count_N_T++;
        }
        else if (strcmp(argv[arg], "gK") == 0) {
            p.not_today[p.not_today_count++] = 2;
            count_N_T++;
        }
        else if (strcmp(argv[arg], "gL") == 0) {
            p.not_today[p.not_today_count++] = 3;
            count_N_T++;
        }
        else if (strcmp(argv[arg], "VNa") == 0) {
            p.not_today[p.not_today_count++] = 4;
            count_N_T++;
        }
        else if (strcmp(argv[arg], "VK") == 0) {
            p.not_today[p.not_today_count++] = 5;
            count_N_T++;
        }
        else if (strcmp(argv[arg], "VL") == 0) {
            p.not_today[p.not_today_count++] = 6;
            count_N_T++;
        }
        else if (strcmp(argv[arg], "sn") == 0) {
            p.not_today[p.not_today_count++] = 7;
            count_N_T++;
        }
        else if (strcmp(argv[arg], "sm") == 0) {
            p.not_today[p.not_today_count++] = 8;
            count_N_T++;
        }
        else if (strcmp(argv[arg], "sh") == 0) {
            p.not_today[p.not_today_count++] = 9;
            count_N_T++;
        }
    }

    if (p.not_today_count == 0) {
        p.not_today_count = 10;
        count_N_T = 9;

        for (int i = 0; i < 10; i++)
            p.not_today[i] = i;
    }

    dim = 4 + count_N_T * 4;
}

    Solver *solver_sens = solver_unit(dim);

    for (int i = 0; i < dim; i++) {
        solver_sens->Atol[i] = 1e-12;
        solver_sens->Rtol[i] = 1e-9;
    }



    /*
    if (argc > 8)
        solver->Rtol[0] = atof(argv[8]);
    if (argc > 9)
        solver->Rtol[1] = atof(argv[9]);
    if (argc > 10)
        solver->Rtol[2] = atof(argv[10]);
    if (argc > 11)
        solver->Rtol[4] = atof(argv[11]);
     */
    // Для calculus - теста
    int global = 0;
    double x[4] = {0.0, 0.05293, 0.59612, 0.31768};

    double x1[4] = {0.0, 0.042, 0.608, 0.6};

    double x2[44] = {0.0};


    if (use_calculus == 1) {
        Test_slop *r = malloc(sizeof(Test_slop));
        Neural_data *j = malloc(sizeof(Neural_data));

        calculus(r, j, solver, x, h, f, &p, tol, t, t_end, &global, as, hk);

        free(r);
        free(j);
    } else if (use_calculus == 0) {
        tol = 1e-14;
        double h_long = h;
        while (t < t_end) {

            printf("%.15le %.15le %.15le %.15le %.15le\n",
                   t, -77.5 - x[0], x[1], x[2], x[3]);
            if (strcmp(method, "rk4") == 0) {
                rk4(solver, x, h, f, &p, &global);
                t += h;
            } else if (strcmp(method, "dp") == 0) {
                h_long = Dormand_Prince(solver, x, h_long, f, &p, as, &global);
                t += h_long;
            } else if (strcmp(method, "mid") == 0) {
                midpoint(solver, x, h, f, &p, &global);
                t += h;
            } else {
                return 1;
            }
        }
    } else if (use_calculus == 2) {
        h = 0.008;
        justice(lord);

        FILE *experiment = fopen("experiment.txt", "w");
        if (experiment == NULL) {
            printf("That resource must be mobilized.\n");
            return 1;
        }
        for (int i = 0; i < lord->n; i++) {
            fprintf(experiment, "%15le %15le\n",
                    lord->ignominious_time[i],
                    lord->ignominious_voltage[i]);
        }
        fclose(experiment);

        int diam = (dim - 4) / 4;
        int data_count = lord->n;
        int there_are_not_even_two_hundred = 45000;
        if (there_are_not_even_two_hundred > data_count)
            there_are_not_even_two_hundred = data_count;
        int wire = 2500;
        int i_ve_counted = there_are_not_even_two_hundred + wire;

        double *voltage = malloc(i_ve_counted * sizeof(double));
        double *good_times = malloc(diam * i_ve_counted * sizeof(double));
        double *r = malloc(there_are_not_even_two_hundred * sizeof(double));
        double delta[10];
        double lambda = 1e-2;



        FILE *rk4_0 = fopen("rk4_0.txt", "w");
        p.ladder = 0;
        p.Iext = -5.0;
        double t2 = -1.0;
        x[0] = 0.0;
        x[1] = 0.042;
        x[2] = 0.608;
        x[3] = 0.6;



        while (t2 <= 880.0) {
            if (t2 >= 400.0 && rk4_0 != NULL)
                fprintf(rk4_0, "%.15le %.15le\n", t2, -c - x[0]);
            rk4(solver, x, h, f, &p, &global);
            t2 += h;
        }
        if (rk4_0 != NULL)
            fclose(rk4_0);

        int exp_top = 0;
        for (int i = 1; i < 5000; i++) {
            if (lord->ignominious_voltage[i] > 10.0 &&
                lord->ignominious_voltage[i] >= lord->ignominious_voltage[i - 1] &&
                lord->ignominious_voltage[i] >= lord->ignominious_voltage[i + 1]) {
                exp_top = i;
                break;
            }
        }

        p.ladder = 0;
        p.Iext = -5.0;
        t2 = -1.0;
        x[0] = 0.0;
        x[1] = 0.042;
        x[2] = 0.608;
        x[3] = 0.6;



        for (int iteration = 0; iteration < gift; iteration++) {
            int current = 2800;
            if (iteration < 25) {
                current = 2800;
            } else if (iteration < 55) {
                current = 5500;
            } else if (iteration < 90) {
                current = 12000;

            } else if (iteration < 110) {
            current = 13000;
            }
            else {
                current = there_are_not_even_two_hundred;
            }


            if (iteration == 25 || iteration == 55 || iteration == 90 || iteration == 110) {
                lambda = 1e-2;
            }






            int illusions = current + wire;

            for (int i = 0; i < 44; i++)
                x2[i] = 0.0;

            x2[0] = 0.0;
            x2[1] = 0.042;
            x2[2] = 0.608;
            x2[3] = 0.6;

            p.ladder = 1;
            p.Iext = -5.0;
            t2 = -1.0;
            int index = 0;

            while (index < illusions) {
                if (t2 >= 400.0) {
                    voltage[index] = -c - x2[0];
                    int q = 0;
                    for (int a = 0; a < p.not_today_count; a++) {
                        if (p.not_today[a] == 0)
                            continue;
                        good_times[q * i_ve_counted + index] = x2[4 + q * 4];
                        q++;
                    }
                    index++;
                }
                rk4(solver_sens, x2, h, f, &p, &global);
                t2 += h;
            }

            // совершим выравнивае первого пика модели
            int mod_top = exp_top;
            for (int i = exp_top + 1; i < exp_top + wire - 1; i++) {
                if (voltage[i] > -10.0 && voltage[i] >= voltage[i - 1] && voltage[i] >= voltage[i + 1]) {
                    mod_top = i;
                    break;
                }
            }
            int bow = mod_top - exp_top;



            double sum_r_2 = 0.0;
            double sum_r_2_1 = 0.0;
            for (int i = 0; i < current; i++) {
                r[i] = voltage[i + bow] - lord->ignominious_voltage[i];
                double w = (lord->ignominious_voltage[i] > 10.0) ? 13.0 : 1.0;
                sum_r_2 += w * r[i] * r[i];
                sum_r_2_1 += r[i] * r[i];
            }
            printf("iteration %d\tRoot Mean Square Error = %.15le\tsum_r_2 = %.15le\tlambda = %.15le\n",
                   iteration, sqrt(sum_r_2_1 / current), sum_r_2, lambda);

            int k = p.not_today_count;
            double A[10][10] = {{0.0}};
            double b[10] = {0.0};
            double J[10];

            for (int i = 0; i < current; i++) {
                int q = 0;
                for (int a = 0; a < k; a++) {
                    if (p.not_today[a] == 0) {
                        J[a] = -1.0;
                    } else {
                        J[a] = -good_times[q * i_ve_counted + (i + bow)];
                        q++;
                    }
                }
                double w = (lord->ignominious_voltage[i] > 10.0) ? 13.0 : 1.0;
                for (int g = 0; g < k; g++) {
                    b[g] -= w * J[g] * r[i];
                    for (int j = 0; j < k; j++)
                        A[g][j] += w * J[g] * J[j];
                }
            }

            for (int q = 0; q < k; q++)
                A[q][q] += lambda * (A[q][q] + 1.0);
            for (int q = k; q < 10; q++)
                A[q][q] = 1.0;



            if (!solve_10x10(A, b, delta)) {
                lambda *= 1e+1;
                continue;
            }


            double old_c = c, old_gNa = gNa, old_gK = gK, old_gL = gL;
            double old_VNa = VNa, old_VK = VK, old_VL = VL;
            double old_sn = sn, old_sm = sm, old_sh = sh;

            for (int i = 0; i < p.not_today_count; i++) {
                switch (p.not_today[i]) {
                    case 0:
                        c += delta[i];
                        break;
                    case 1:
                        gNa += delta[i];
                        break;
                    case 2:
                        gK += delta[i];
                        break;
                    case 3:
                        gL += delta[i];
                        break;
                    case 4:
                        VNa += delta[i];
                        break;
                    case 5:
                        VK += delta[i];
                        break;
                    case 6:
                        VL += delta[i];
                        break;
                    case 7:
                        sn += delta[i];
                        break;
                    case 8:
                        sm += delta[i];
                        break;
                    case 9:
                        sh += delta[i];
                        break;
                }
            }


            p.ladder = 0;
            x[0] = 0.0;
            x[1] = 0.042;
            x[2] = 0.608;
            x[3] = 0.6;
            t2 = -1.0;
            int index_1 = 0;
            int pit = 1;


            double vmin = 1e9, vmax = -1e9;
            while (index_1 < illusions) {
                if (t2 >= 400.0) {
                    double v = -c - x[0];
                    voltage[index_1++] = v;
                    if (index_1 > illusions / 2) {
                        if ((vmax - vmin) < 33.67) pit = 0;
                    }
                    if (v < vmin) vmin = v;
                    if (v > vmax) vmax = v;
                }
                rk4(solver, x, h, f, &p, &global);
                t2 += h;
            }
            if (pit && (vmax - vmin) < 70.67) pit = 0;

            double new_sum;
            if (pit) {
                int hound = exp_top;
                for (int i = exp_top + 1; i < exp_top + wire - 1; i++) {
                    if (voltage[i] > -10.0 && voltage[i] >= voltage[i - 1] && voltage[i] >= voltage[i + 1]) {
                        hound = i;
                        break;
                    }
                }
                int jealous = hound - exp_top;


                new_sum = 0.0;
                for (int i = 0; i < current; i++) {
                    double d = voltage[i + jealous] - lord->ignominious_voltage[i];
                    double w = (lord->ignominious_voltage[i] > 10.0) ? 13.0 : 1.0;
                    new_sum += w * d * d;
                }
            }




            if (pit && new_sum < sum_r_2){
                lambda *= 1e-1;

                if (lambda < 1e-6)
                    lambda = 1e-6;
                printf("  c = %.15le gNa = %.15le gK = %.15le gL = %.15le VNa = %.15le VK = %.15le VL = %.15le sn = %.15le sm = %.15le sh = %.15le\n",
                       c, gNa, gK, gL, VNa, VK, VL, sn, sm, sh);





            } else {
                c = old_c;
                gNa = old_gNa;
                gK = old_gK;
                gL = old_gL;
                VNa = old_VNa;
                VK = old_VK;
                VL = old_VL;
                sn = old_sn;
                sm = old_sm;
                sh = old_sh;


                lambda *= 1e+1;
                if (lambda > 1e6) {
                    if (iteration < 24)
                        iteration = 24;
                    else if (iteration < 54)
                        iteration = 54;
                    else if (iteration < 89)
                        iteration = 89;
                    else if (iteration < 109)
                        iteration = 109;
                    else
                        break;
                }
            }
        }
        double *look_around_you = malloc((size_t) (data_count + wire) * sizeof(double));
        p.ladder = 0;
        p.Iext = -5.0;
        t = -1.0;
        x[0] = 0.0;
        x[1] = 0.042;
        x[2] = 0.608;
        x[3] = 0.6;
        int index2 = 0;
        while (index2 < data_count + wire) {
            if (t >= 400.0)
                look_around_you[index2++] = -c - x[0];
            rk4(solver, x, h, f, &p, &global);
            t += h;
        }



        int new_top = exp_top;
        for (int i = exp_top + 1; i < exp_top + wire - 1; i++) {
            if (look_around_you[i] > -10.0 && look_around_you[i] >= look_around_you[i - 1] && look_around_you[i] >= look_around_you[i + 1]) {
                new_top = i;
                break;
            }
        }
        int bottom = new_top - exp_top;



        t_end = 880.0;
        x[0] = 0.0;
        x[1] = 0.042;
        x[2] = 0.608;
        x[3] = 0.6;
        p.ladder = 0;

        t = -1.0;

        p.ladder = 0;
        FILE *rk4_1 = fopen("rk4.txt", "w");
        if (rk4_1 != NULL) {
            for (int i = 0; i < data_count; i++)
                fprintf(rk4_1, "%.15le %.15le\n", lord->ignominious_time[i], look_around_you[i + bottom]);
            fclose(rk4_1);
        }


        free(look_around_you);
        free(voltage);
        free(good_times);
        free(r);
    }
}
