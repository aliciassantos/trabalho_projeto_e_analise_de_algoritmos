public class Main
{
    static int[] BUBBLESORT(int[] A, int n) {
        for (int i = 0; i < n; i++){
        
        // j vai decrescendo até i + 1
            for (int j = n - 1; j > i; j--) { // Correção: alterado de j > 1 para j > i
                if (A[j] < A[j - 1]) {
                
                    // Troca os elementos adjacentes
                    int temp = A[j];
                    A[j] = A[j - 1];
                    A[j - 1] = temp;
                
                }   
            }
        }
    // retorna o vetor ordenado     
    return A;
    }
    
    static int PARTITION(int[] A, int menor, int maior) {
        // Escolhe o último elemento do segmento atual como o pivô
        int pivo = A[maior]; 
        
        // Índice do menor elemento. Funciona como uma fronteira que indica
        // a posição correta onde o próximo elemento menor que o pivô deve ficar.
        int i = menor - 1;
        
        // Percorre todo o segmento atual do vetor, com exceção do pivô
        for (int j = menor; j <= maior - 1; j++) {
            
            // Se o elemento atual for menor ou igual ao pivô
            if (A[j] <= pivo) {
                i++; 
                
                // Realiza a troca entre A[i] e A[j]
                int temp = A[i];
                A[i] = A[j];
                A[j] = temp;
            }
        }
        
        // Coloca o pivô na sua posição correta definitiva
        int temp = A[i + 1];
        A[i + 1] = A[maior];
        A[maior] = temp;
        
        // Retorna a posição correta do pivô, usada para as próximas divisões recursivas
        return i + 1;
    }    


    static int[] QUICKSORT(int[] A, int menor, int maior) {
        // Continua apenas se o segmento tiver pelo menos dois elementos
        if (menor < maior) {
            
            // Descobre o índice de partição
            int pivo = PARTITION(A, menor, maior); 
            
            // Chamada recursiva para ordenar a sublista da esquerda
            QUICKSORT(A, menor, pivo - 1); 
            
            // Chamada recursiva para ordenar a sublista da direita
            QUICKSORT(A, pivo + 1, maior); 
        }
        
        // Retorna o vetor já rearranjado e em ordem crescente
        return A; 
    }
        
    	public static void main(String[] args) {
    	    
    	    int[] A = {3, 4, 1, 8, 7};
    	    int[] B = {23, 31, 10, 2, 1, 93};
    	    
    	    A = BUBBLESORT(A, 5);
    	    B = QUICKSORT(B, 0, 5);
    	    
    	    System.out.println("---------------------EXEMPLO DE BUBBLE SORT-------------------- \n");
    	    System.out.println(java.util.Arrays.toString(A));
    	    
    	    System.out.println("---------------------EXEMPLO DE QUICK SORT-------------------- \n");
    	    System.out.println(java.util.Arrays.toString(B));
    	    
    	}
    }

