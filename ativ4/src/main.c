#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <gmp.h>
#include <mpi.h>


int main(int argc, char* argv[]){

        int digits = 60000;         



        MPI_Init(&argc, &argv);
        
        MPI_Comm comm = MPI_COMM_WORLD;

        int rank = 0;
        MPI_Comm_rank(comm, &rank);
        //printf("Proc number: %d\n", rank);

        int commSize = 0;
        MPI_Comm_size(comm, &commSize);
        //printf("Proc size: %d\n", commSize);

        double startTime = MPI_Wtime(); 
        mpf_set_default_prec((digits*4) + 64);

        //=TIMEDCODE=========================================================================

        mpf_t sum, term, k;
        mpf_init_set_ui(sum, 0);
        mpf_init_set_ui(term, 1); // term_0 = 1 / 0! = 1
        mpf_init_set_ui(k, 0);
        int guard = digits+2;

        mpf_t base_ten, ten_pow, threshold;
        mpf_init_set_ui(base_ten, 10);
        mpf_init(ten_pow);
        mpf_init(threshold);

        mpf_pow_ui(ten_pow, base_ten, (unsigned long)guard); 
        mpf_ui_div(threshold, 1, ten_pow);

        mpz_t intFatorial;
        mpf_t fFatorial;
        mpz_init(intFatorial);
        mpf_init(fFatorial);
        for (unsigned long i = rank; ; i += commSize) {
                if (mpf_cmp(term, threshold) < 0) {
                        break;
                }
                mpz_fac_ui(intFatorial, i);
                mpf_set_z(fFatorial, intFatorial);
                mpf_ui_div(term, 1, fFatorial);
                mpf_add(sum, sum, term);
        }
        
        //gmp_printf("Rank %d: e = %.*Ff\n",rank, digits, sum);
        
        int prec_digs = digits + guard + 16;
        char* local_string;
        int len = gmp_asprintf(&local_string, "%.*Ff", prec_digs, sum);

        if(rank != 0){
                int str_len = len + 1;
                MPI_Send(&str_len, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
                MPI_Send(local_string, str_len, MPI_CHAR, 0, 1, MPI_COMM_WORLD);
        }else{
                for(int i = 1; i < commSize; i++){
                        //printf("Receiving\n");
                        int recv_len = 0;
                        MPI_Recv(&recv_len, 1, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);


                        char* recv_string = malloc(recv_len);
                        MPI_Recv(recv_string, recv_len, MPI_CHAR, i, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                        mpf_t remoteVal;
                        mpf_init(remoteVal);
                        if (mpf_set_str(remoteVal, recv_string, 10) == 0) {
                                //printf("Summing\n");
                                mpf_add(sum, sum, remoteVal);
                        }
                        free(recv_string);
                }
                //gmp_printf("Rank %d: e = %.30Ff\n",rank, sum);
                //gmp_printf("Rank %d: e = %.*Ff\n",rank, digits, sum);
                double endtime = MPI_Wtime();

                double timeElapsed = endtime-startTime;
                gmp_printf("Result: e = %.*Ff (cut pra caber)\n", 10, sum);
                printf("Digits: %d \n", digits);
                printf("Time elapsed: %.5f seconds\n", timeElapsed);
        }

        mpf_clear(sum);
        mpf_clear(term);
        mpf_clear(k);
        mpf_clear(base_ten);
        mpf_clear(ten_pow);
        mpf_clear(threshold);
        MPI_Finalize();
        return 0;
}
