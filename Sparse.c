#include <stdio.h>

void sortTranspose(int trans[][3], int n) {
    for (int i = 1; i < n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (trans[i][0] > trans[j][0] || 
               (trans[i][0] == trans[j][0] && trans[i][1] > trans[j][1])) {
                // Swap rows
                for (int k = 0; k < 3; k++) {
                    int temp = trans[i][k];
                    trans[i][k] = trans[j][k];
                    trans[j][k] = temp;
                }
            }
        }
    }
}

int main() {
    int r1, c1, r2, c2, mat1[100][100], mat2[100][100];
    int re[100][100], t1[100][3], t2[100][3];
    int count1 = 0, count2 = 0, c = 0;

    printf("enter the row and column of matrix A: ");
    scanf("%d %d", &r1, &c1);
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c1; j++) {
            printf("element[%d][%d]: ", i, j);
            scanf("%d", &mat1[i][j]);
            if (mat1[i][j] != 0) {
                count1++;
                t1[count1][0] = i;
                t1[count1][1] = j;
                t1[count1][2] = mat1[i][j];
            }
        }
    }

    printf("enter the row and column of matrix B: ");
    scanf("%d %d", &r2, &c2);
    for (int i = 0; i < r2; i++) {
        for (int j = 0; j < c2; j++) {
            printf("element[%d][%d]: ", i, j);
            scanf("%d", &mat2[i][j]);
            if (mat2[i][j] != 0) {
                count2++;
                t2[count2][0] = i;
                t2[count2][1] = j;
                t2[count2][2] = mat2[i][j];
            }
        }
    }

    t1[0][0] = r1; t1[0][1] = c1; t1[0][2] = count1;
    t2[0][0] = r2; t2[0][1] = c2; t2[0][2] = count2;

    printf("3 tuple format of sparse matrix 1:\n");
    for (int i = 0; i <= count1; i++) {
        printf("%d %d %d\n", t1[i][0], t1[i][1], t1[i][2]);
    }
    printf("3 tuple format of sparse matrix 2:\n");
    for (int i = 0; i <= count2; i++) {
        printf("%d %d %d\n", t2[i][0], t2[i][1], t2[i][2]);
    }

    while (c != 3) {
        printf("\n----MENU----\n");
        printf("1.Transpose(1/2)\n2.Sum of two sparse matrix\n3.EXIT\n");
        printf("enter the choice: ");
        scanf("%d", &c);
        switch (c) {
            case 1: {
                int ch;
                printf("enter 1 for matrix 1 and 2 for matrix 2: ");
                scanf("%d", &ch);

                if (ch == 1) {
                    printf("\nTranspose of 3-tuple for matrix A:\n");
                    int trans[100][3];
                    trans[0][0] = c1;
                    trans[0][1] = r1;
                    trans[0][2] = count1;
                    for (int i = 1; i <= count1; i++) {
                        trans[i][0] = t1[i][1]; // swap row and col
                        trans[i][1] = t1[i][0];
                        trans[i][2] = t1[i][2];
                    }
                    sortTranspose(trans, count1);
                    for (int i = 0; i <= count1; i++) {
                        printf("%d %d %d\n", trans[i][0], trans[i][1], trans[i][2]);
                    }
                } else if (ch == 2) {
                    printf("\nTranspose of 3-tuple for matrix B:\n");
                    int trans[100][3];
                    trans[0][0] = c2;
                    trans[0][1] = r2;
                    trans[0][2] = count2;
                    for (int i = 1; i <= count2; i++) {
                        trans[i][0] = t2[i][1]; // swap row and col
                        trans[i][1] = t2[i][0];
                        trans[i][2] = t2[i][2];
                    }
                    sortTranspose(trans, count2);
                    for (int i = 0; i <= count2; i++) {
                        printf("%d %d %d\n", trans[i][0], trans[i][1], trans[i][2]);
                    }
                }
                break;
            }

            case 2: {
                if (r1 != r2 || c1 != c2) {
                    printf("cannot add matrix!!");
                } else {
                    re[0][0] = r1; re[0][1] = c1;
                    int m = 1, n = 1, k = 1;
                    for (int i = 0; i < r1; i++) {
                        for (int j = 0; j < c1; j++) {
                            if (t1[m][0] == i && t1[m][1] == j && t2[n][0] == i && t2[n][1] == j) {
                                re[k][0] = i;
                                re[k][1] = j;
                                re[k][2] = t1[m][2] + t2[n][2];
                                m++; n++; k++;
                            } else if (t1[m][0] == i && t1[m][1] == j) {
                                re[k][0] = i;
                                re[k][1] = j;
                                re[k][2] = t1[m][2];
                                m++; k++;
                            } else if (t2[n][0] == i && t2[n][1] == j) {
                                re[k][0] = i;
                                re[k][1] = j;
                                re[k][2] = t2[n][2];
                                n++; k++;
                            }
                        }
                    }
                    re[0][2] = k - 1;
                    printf("\nresultant matrix \n");
                    for (int i = 0; i < k; i++) {
                        printf("%d %d %d\n", re[i][0], re[i][1], re[i][2]);
                    }
                }
                break;
            }

            case 3:
                printf("exiting.....");
                break;

            default:
                printf("invalid");
                break;
        }
    }
    return 0;
}
