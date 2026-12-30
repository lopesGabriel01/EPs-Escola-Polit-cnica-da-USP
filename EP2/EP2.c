#include <stdio.h>

double s_X(double x[], int n);
double s_Y(double y[], int n);
double s_XY(double x[], double y[], int n);
double s_XX(double x[], int n);
void regressao_linear(double x[], double y[], int n, double *pa, double *pb);
double EQM(double x[], double y[], int n, double a, double b);

int main() {
    int n,i;
    double x[10000], y[10000];
    double pa,pb;

    printf("Digite o numero de pontos pra a regressao linear: ");
    scanf("%d", &n);

    for(i=0; i < n; i++){
        printf("Digite as coordenadas do ponto %d: ", (i+1));
        scanf("%lf %lf", &x[i], &y[i]);
    }

    regressao_linear(x,y,n,&pa,&pb);
    ;

    printf("y = %lf + %lf x", pa, pb);
    printf("\nErro quadrado medio: %lf", EQM(x,y,n,pa,pb));

    return 0;
}

/* Parametros: (vetor de double) x eh um vetor com todos os valores da variavel
 *                               independente
 *             (int) n eh o tamanho do vetor x
 * Retorno:    (double) o valor de s_X de acordo com a equacao exibida na pagina
 *                      3 do enunciado do EP2
 */
double s_X(double x[], int n) {
    int i; double soma =0;

    for(i=0; i < n; i++){
        soma = soma + x[i];
    }
return soma;
}

/* Parametros: (vetor de double) y eh um vetor com todos os valores da variavel
 *                               dependente
 *             (int) n eh o tamanho do vetor y
 * Retorno:    (double) o valor de s_Y de acordo com a equacao exibida na pagina
 *                      3 do enunciado do EP2
 */
double s_Y(double y[], int n) {
    int i; double soma =0;

    for(i=0; i < n; i++){
        soma = soma + y[i];
    }
return soma;
}

/* Parametros: (vetor de double) x eh um vetor com todos os valores da variavel
 *                               independente
 *             (vetor de double) y eh um vetor com todos os valores da variavel
 *                               dependente
 *             (int) n eh o tamanho do vetor x, que eh o mesmo tamanho do vetor y
 * Retorno:    (double) o valor de s_XY de acordo com a equacao exibida na
 *                      pagina 3 do enunciado do EP2
 */
double s_XY(double x[], double y[], int n) {
    int i; double somaXY =0;

    for(i=0; i < n; i++){
        somaXY = somaXY + (x[i]*y[i]);
    }
    return somaXY;
}

/* Parametros: (vetor de double) x eh um vetor com todos os valores da variavel
 *                               independente
 *             (int) n eh o tamanho do vetor x
 * Retorno:    (double) o valor de s_XX de acordo com a equacao exibida na
 *                      pagina 3 do enunciado do EP2
 */
double s_XX(double x[], int n) {
    int i; double somaXX =0;

    for(i=0; i < n; i++){
        somaXX = somaXX + (x[i]*x[i]);
    }
    return somaXX;
}

/* Parametros: (vetor de double) x eh um vetor com todos os valores da variavel
 *                               independente
 *             (vetor de double) y eh um vetor com todos os valores da variavel
 *                               dependente
 *             (int) n eh o tamanho do vetor x, que eh o mesmo tamanho do vetor y
 *             (ponteiro para double) pa eh o intercepto da reta da regressao
 *                                    linear simples que serah calculado pela
 *                                    funcao
 *             (ponteiro para double) pb eh o coeficiente angular da reta da
 *                                    regressao linear simples que serah
 *                                    calculado pela funcao
 * Retorno:    nenhum retorno de forma direta com return. Indiretamente os
 *             valores dos coeficientes da regressao linear sao retornados em pa
 *             e em pb
 */
void regressao_linear(double x[], double y[], int n, double *pa, double *pb) {
    
    *pb = ((n*s_XY(x, y, n) - s_X(x, n)*s_Y(y,n)))/((n*s_XX(x,n) - s_X(x, n)*s_X(x, n)));

    *pa = (s_Y(y, n) - (*pb * s_X(x, n)) )/n;

}

/* Parametros: (vetor de double) x eh um vetor com todos os valores da variavel
 *                               independente
 *             (vetor de double) y eh um vetor com todos os valores da variavel
 *                               dependente
 *             (int) n eh o tamanho do vetor x, que eh o mesmo tamanho do vetor y
 *             (double) a eh o intercepto da reta da regressao linear simples
 *             (double) b eh o coeficiente angular da reta da regressao linear
 *                        simples
 * Retorno:    (double) o valor do erro quadrado medio de acordo com a equacao
 *                      exibida na pagina 3 do enunciado do EP2
 */
double EQM(double x[], double y[], int n, double a, double b) {
    double erro =0; int i;

    for (i = 0; i < n; i++){
        erro = erro + (y[i] - (a + b*x[i]))*(y[i] - (a + b*x[i]));
    }
    
    return erro/n;
}