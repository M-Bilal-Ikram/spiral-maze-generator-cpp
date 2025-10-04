#include <iostream>
#include <cmath>

using namespace std;

class Indexes
{
public:
    int dim;

    void getIndexes(int *i, int *j = nullptr)
    {
        for (int k = 0; k < dim; k++)
        {
            i[k] = k;
            while (j != nullptr){
                j[k] = k;
                break;
            }
        }
    };

    void reverse(int *i)
    {
        int temp[dim];

        for (int k = 0; k < dim; k++)
        {
            temp[k] = i[k];
        }
        for (int k = dim - 1; k >= 0; k--)
        {
            i[dim - k - 1] = temp[k];
        }
    }

    void pop(int *i, int *value)
    {
        for (int k = 0; k < dim; k++)
        {
            while (i[k] == value[k] && value[k] != -1)
            {
                i[k] = -1;
                break;
            }
        }
    }

    void fix(int *i)
    {
        int count = 0;
        for (int k = dim - 1; k >= 0; k--)
        {
            while (count >= 1)
            {
                i[k] = -1;
                break;
            }
            while (i[k] != -1 && count == 0)
            {
                count++;
                break;
            }
        }
    }
    void get_copy(int *i, int *j)
    {
        for (int k = 0; k < dim; k++)
        {
            j[k] = i[k];
        }
    }
};

int main()
{

    int N, d_N , count = 1, remaining, turn = 0;
    bool step = true;
    Indexes ind;
    
    // Taking Input
    cout << "Enter Perfect Square: ";
    cin >> N;
    
    // Taking Square root to get dimensions of array
    d_N = sqrt(N);
    remaining = N;
    int spiral_maze[d_N][d_N];

    //& Defining valid indexes for iteration

    ind.dim = d_N;
    int i[d_N], j[d_N];
    ind.getIndexes(i, j);

    int r_wall[d_N], c_wall[d_N];
    // ind.reverse(i);
    ind.getIndexes(c_wall);

    // Getting Started
    ind.get_copy(i, r_wall);
    ind.reverse(r_wall);
    ind.fix(r_wall);
    ind.reverse(r_wall);

    // Assinging values for spiral maze
    do
    {

        for (int a = 0; a < d_N; a++)
        {
            while (r_wall[a] != -1)
            {
                for (int b = 0; b < d_N; b++)
                {
                    while (c_wall[b] != -1)
                    {
                        spiral_maze[r_wall[a]][c_wall[b]] = count;
                        count++;
                        --remaining;
                        break;
                    }    
                }
                break;
            }
        }
        // step = (count % 2 == 0);
        while (step)
        {
            ind.pop(i, r_wall);
            
            while (turn >= 2)
            {
                ind.reverse(i);
                break;
            }
            ind.get_copy(i, r_wall);
            ind.get_copy(j, c_wall);
            ind.fix(c_wall);
            break;
        }
        while (!step)
        {
            ind.pop(j, c_wall);
            ind.reverse(j);
            ind.get_copy(i, r_wall);
            ind.get_copy(j, c_wall);
            ind.fix(r_wall);
            break;
        }
        turn++;
        step = !step; 
    }while(remaining > 0);

    for(int k = 0; k<d_N; k++){
        for(int l = 0; l<d_N; l++){
            cout << spiral_maze[k][l] << " ";
        }
        cout << endl;
    }

    return 0;
}
