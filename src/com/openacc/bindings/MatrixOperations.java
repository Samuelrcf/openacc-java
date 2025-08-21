package com.openacc.bindings;

import java.util.Random;
import java.util.Scanner;

public class MatrixOperations {

    static {
        NativeLibraryLoader.load();
    }

    public native float[][] multiply(float[][] a, float[][] b);

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        System.out.print("Tamanho da matriz (n x n): ");
        int n = sc.nextInt();

        float[][] a = new float[n][n];
        float[][] b = new float[n][n];

        Random rand = new Random();

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                a[i][j] = 10 + rand.nextInt(90); // 10 a 99
                b[i][j] = 10 + rand.nextInt(90);
            }
        }

        MatrixOperations mo = new MatrixOperations();

        long startTime = System.currentTimeMillis();

        float[][] c = mo.multiply(a, b);

        long endTime = System.currentTimeMillis();

        System.out.println("Tempo de execução da multiplicação: " + (endTime - startTime) + " ms");

        if (n <= 10) {
            System.out.println("Resultado da multiplicação:");
            for (float[] row : c) {
                for (float val : row)
                    System.out.print(val + " ");
                System.out.println();
            }
        } else {
            System.out.println("Matriz muito grande para exibir o resultado.");
        }
    }
}
