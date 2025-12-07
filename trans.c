/* 
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */ 
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

void loopThrougBlocks(int M, int N, int A[N][M], int B[M][N], int i, int j, int theHumbleBlock );

void nonDiagBlocks(int M, int N, int A[N][M], int B[M][N], int i, int j, int theHumbleBlock);

/* 
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded. 
 */
char transpose_diag_desc[] = "Transpose submission";
void transposeDiag(int M, int N, int A[N][M], int B[M][N]) {
    int block = 32;  
    for (int i = 0; i < N; i += block) {
        for (int j = 0; j < M; j += block) {

            int rowEnd = (i + block < N) ? (i + block) : N;
            int colEnd = (j + block < M) ? (j + block) : M;
            for (int row = i; row < rowEnd; row++) {
                int diagonal = -1;
                int temp = 0;

                for (int col = j; col < colEnd; col++) {

                    if (row == col) {
                    
                        temp = A[row][col];
                        diagonal = row;
                    } else {
                        B[col][row] = A[row][col];
                    }
                }

                // Only write diagonal if block lies on the matrix diagonal
                if (diagonal != -1 && i == j) {
                    B[diagonal][diagonal] = temp;
                }
            }
        }
    }
}

    
void nonDiagBlocks(int M, int N, int A[N][M], int B[M][N], int i, int j, int theHumbleBlock){
    for (int row = i; row < theHumbleBlock+i; row++) {
        for (int col = j; col < theHumbleBlock+j; col++) {
            B[col][row] = A[row][col];
        }
    }
}

// char transpose_diag_desc[]="Transpose submission";
// void transposeDiag(int M, int N, int A[N][M], int B[M][N]){
//     int i,j,row,col,diagonal,temp;
//     int theHumbleBlock=7;

//     for (i = 0; i < M; i += theHumbleBlock){

//         for (j = 0; j < N; j += theHumbleBlock){


//             for(row=i;row<theHumbleBlock+i;row++){

//                 for(col=j;col<theHumbleBlock+j; col++){

//                     if(col==row){
//                         temp=A[row][col];
//                         diagonal =row;
//                     }else{
//                         B[col][row] = A[row][col];
//                     }
                    
            
//                 }
//                 if(i==j){
//                     B[diagonal][diagonal]=temp;
//                 }
//             }
            
//             // nonDiagBlocks(M,N,A,B,i,j,theHumbleBlock);
            
//         }
//     }
    

// }



/**
Loops through blocks
*/

void loopThrougBlocks(int M, int N, int A[N][M], int B[M][N], int i, int j, int theHumbleBlock){
    //even rows, odd colms
    int row, col;
    for(row=i;row<theHumbleBlock+i;row+=2){

        for(col=j+1;col<theHumbleBlock+j; col+=2){
            B[col][row] = A[row][col];
            
        }
    }

    //diag temp vars
    int diag1;
    int diag2;
    int diag3;
    int diag4;
    diag1=diag2=diag3=diag4=0;

    int flag =0;

    //even rows, even colm
    for(row=i;row<theHumbleBlock+i;row+=2){
        for(col=j;col<theHumbleBlock+j;col+=2){
            //Store diagonals
            if (col == row){ 
                flag =1;
                switch((row-i)/2) {
                    case 0 : {
                        diag1 = A[row][col];
                        break;
                    }
                    case 1 : {
                        diag2 = A[row][col];
                        break;
                    }
                    case 2 : {
                        diag3 = A[row][col];
                        break;
                    }
                    case 3 : {
                        diag4 = A[row][col];
                    
                        break;
                    }
                }
            }else{
                //Place others
                B[col][row] = A[row][col]; 
            }
                
        }  
        //Load even diags     
               

    }

    if(flag){

        B[i][i] = diag1;

        B[i+2][i+2] = diag2;
       
        B[i+4][i+4] = diag3;
    
        B[i+6][i+6] = diag4;
        flag=0;
    

    }
    

    

    //odd rows, even colms            

    for(row=i+1;row<theHumbleBlock+i;row+=2){

        for(col=j;col<theHumbleBlock+j; col+=2){
            B[col][row] = A[row][col]; 

        }   
    
    }
    
    //odd rows, odd colms
    flag=0;

    for(row=i+1;row<theHumbleBlock+i;row+=2){
        for(col=j+1;col<theHumbleBlock+j;col+=2){

            if (col == row){
                flag =1;
                //store diags
                switch((row-i)/2) {
                    case 0 : {
                        diag1 = A[row][col];
                        break;
                    }
                    case 1 : {
                        diag2 = A[row][col];
                        break;
                    }
                    case 2 : {
                        diag3 = A[row][col];
                        break;
                    }
                    case 3 : {
                        diag4 = A[row][col];
                        break;
                    }
                }
            }else{
                B[col][row] = A[row][col]; 
            }
                
        }     
               

    }

    if(flag){
        //Load odd diags
        B[i+1][i+1] = diag1;
        B[i+3][i+3] = diag2;
        B[i+5][i+5] = diag3;
        B[i+7][i+7] = diag4;
    
        flag=0;
    

    }

    
}

/* 
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }    

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions(){
   // registerTransFunction(transpose_submit, transpose_submit_desc); 
    registerTransFunction(trans,transpose_diag_desc);
    //registerTransFunction(trans,trans_desc);

}

/* 
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{

    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                printf("NOT MATRIX \n");
                return 0;
            }
        }
    }
    return 1;
}

