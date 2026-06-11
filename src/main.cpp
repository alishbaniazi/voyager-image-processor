#include <iostream>
#include <string>
#include <fstream>
using namespace std;
//function prototypes
void initialiser(int matrix[][64][3], int rownum);
void display(int matrix[][64][3]);
void monochrome(int matrix[][64][3]);
void brightness(int matrix[][64][3], char sign);
void contrast(int matrix[][64][3], char sign);
void rotation(int matrix[][64][3]);
void blur(int matrix[][64][3], int);
void sharpen(int matrix[][64][3], int);
int analysis(int matrix[][64][3], int, int matrix1[][64][3], int matrix2[][64][3], int matrix3[][64][3], int matrix4[][64][3], int matrix5[][64][3]);

int main() {

    //image matrix
    int matrix1[64][64][3] = { 0 };                  //matrix[row][col][0] = Alpha channel (α) 
    int matrix2[64][64][3] = { 0 };                  // matrix[row][col][1] = Beta channel (β) 
    int matrix3[64][64][3] = { 0 };                  // matrix[row][col][2] = Gamma channel (γ)
    int matrix4[64][64][3] = { 0 };
    int matrix5[64][64][3] = { 0 };

    initialiser(matrix1, 1);
    initialiser(matrix2, 2);
    initialiser(matrix3, 3);
    initialiser(matrix4, 4);
    initialiser(matrix5, 5);

    cout << "Images loading..." << endl << "5 images loaded sucessfully!" << endl;
    while (true) {
        int choice;
        cout << "Enter Image number to render(1-5),0 to exit: ";
        cin >> choice;

        switch (choice) {
        case 0: {
            cout << "Exiting the program..." << endl << "Exited sucessfully!" << endl;
            exit(0);
            break;
        }
        case 1: {
            display(matrix1);
            analysis(matrix1, 1, matrix1, matrix2, matrix3, matrix4, matrix5);
            break;
        }
        case 2: {
            display(matrix2);
            analysis(matrix2, 2, matrix1, matrix2, matrix3, matrix4, matrix5);
            break;
        }
        case 3: {
            display(matrix3);
            analysis(matrix3, 3, matrix1, matrix2, matrix3, matrix4, matrix5);
            break;
        }
        case 4: {
            display(matrix4);
            analysis(matrix4, 4, matrix1, matrix2, matrix3, matrix4, matrix5);
            break;
        }
        case 5: {
            display(matrix5);
            analysis(matrix5, 5, matrix1, matrix2, matrix3, matrix4, matrix5);
            break;
        }
        default: {
            cout << "INVALID INPUT!" << endl;
            break;
        }
        }
    }

}//main


void initialiser(int matrix[][64][3], int rownum) {
    fstream myFile;

    myFile.open("data/images.txt", ios::in);
    if (!myFile.is_open()) {
        cout << "FILE NOT FOUND!" << endl;
        return;
    }
    if (myFile.is_open()) {
        int rowcount = 0;
        string temp;
        for (int i = 0; i < rownum - 1; i++) {
            getline(myFile, temp);                                         //skiping rows upto rownum-1, takes to the row which is required
        }

        for (int i = 0; i < 64; i++) {
            for (int j = 0; j < 64; j++) {
                for (int k = 0; k < 3; k++) {
                    myFile >> matrix[i][j][k];
                }
            }
        }
        myFile.close();
    }
}

void display(int matrix[][64][3]) {
    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 64; j++) {

            cout << "\033[48;2;" << matrix[i][j][0] << ";" << matrix[i][j][1] << ";" << matrix[i][j][2] << "m   \033[0m";                        //added 3 spaces bcz meray compiler p ye square pixel ban ra

        }
        cout << endl;
    }
}





void monochrome(int matrix[][64][3]) {
    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 64; j++) {
            int avg = (matrix[i][j][0] + matrix[i][j][1] + matrix[i][j][2]) / 3;

            matrix[i][j][0] = avg;
            matrix[i][j][1] = avg;
            matrix[i][j][2] = avg;

            cout << "\033[48;2;" << matrix[i][j][0] << ";" << matrix[i][j][1] << ";" << matrix[i][j][2] << "m   \033[0m";

        }
        cout << endl;
    }
}

void brightness(int matrix[][64][3], char sign) {
    int k = sign == '+' ? 20 : -20;

    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 64; j++) {
            matrix[i][j][0] += k;
            matrix[i][j][1] += k;
            matrix[i][j][2] += k;

            matrix[i][j][0] = matrix[i][j][0] > 255 ? 255 : matrix[i][j][0];                           //upper bound
            matrix[i][j][1] = matrix[i][j][1] > 255 ? 255 : matrix[i][j][1];
            matrix[i][j][2] = matrix[i][j][2] > 255 ? 255 : matrix[i][j][2];

            matrix[i][j][0] = matrix[i][j][0] < 0 ? 0 : matrix[i][j][0];                           //lower bound
            matrix[i][j][1] = matrix[i][j][1] < 0 ? 0 : matrix[i][j][1];
            matrix[i][j][2] = matrix[i][j][2] < 0 ? 0 : matrix[i][j][2];
            cout << "\033[48;2;" << matrix[i][j][0] << ";" << matrix[i][j][1] << ";" << matrix[i][j][2] << "m   \033[0m";                        //added 3 spaces bcz meray compiler p ye square pixel ban ra

        }
        cout << endl;
    }
}

void contrast(int matrix[][64][3], char sign) {
    double k = sign == '+' ? 1.2 : 0.8;

    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 64; j++) {
            matrix[i][j][0] = (k * (matrix[i][j][0] - 128)) + 128;
            matrix[i][j][1] = (k * (matrix[i][j][1] - 128)) + 128;
            matrix[i][j][2] = (k * (matrix[i][j][2] - 128)) + 128;


            matrix[i][j][0] = matrix[i][j][0] > 255 ? 255 : matrix[i][j][0];                           //upper bound
            matrix[i][j][1] = matrix[i][j][1] > 255 ? 255 : matrix[i][j][1];
            matrix[i][j][2] = matrix[i][j][2] > 255 ? 255 : matrix[i][j][2];

            matrix[i][j][0] = matrix[i][j][0] < 0 ? 0 : matrix[i][j][0];                           //lower bound
            matrix[i][j][1] = matrix[i][j][1] < 0 ? 0 : matrix[i][j][1];
            matrix[i][j][2] = matrix[i][j][2] < 0 ? 0 : matrix[i][j][2];

            cout << "\033[48;2;" << matrix[i][j][0] << ";" << matrix[i][j][1] << ";" << matrix[i][j][2] << "m   \033[0m";

        }
        cout << endl;
    }
}

void rotation(int matrix[][64][3]) {
    int rot[64][64][3];                                            //temporary matrix for holding rotated values
    for (int j = 63; j >= 0; j--) {
        for (int i = 0; i < 64; i++) {
            rot[i][j][0] = matrix[63 - j][i][0];                               //pehli row in parameter becomes last column
            rot[i][j][1] = matrix[63 - j][i][1];
            rot[i][j][2] = matrix[63 - j][i][2];
        }
    }
    for (int i = 0; i < 64; i++) {                                                //overriding given matrix with rotated values
        for (int j = 0; j < 64; j++) {
            for (int k = 0; k < 3; k++) {
                matrix[i][j][k] = rot[i][j][k];
            }
        }
    }
    display(matrix);
}

void blur(int matrix[][64][3], int matrixnum) {
    int kernal[3][3] = { {1,2,1},                         //for reference 
                      {2,4,2},
                      {1,2,1}
    };
    int copy[64][64][3];                            //creating a temporary copy of the matrix so that we change the orignal neighbouring values, agar ye na banaya hota to changes values p operation perform hojata
    initialiser(copy, matrixnum);

    for (int row = 1; row < 63; row++) {
        for (int col = 1; col < 63; col++) {
            int temp = 0;
            for (int i = 0; i < 3; i++) {                        //calculating for alpha beta and gamma
                temp = (copy[row - 1][col - 1][i] * 1) + (copy[row - 1][col][i] * 2) + (copy[row - 1][col + 1][i] * 1) + (copy[row][col - 1][i] * 2) +
                    (copy[row][col][i] * 4) + (copy[row][col + 1][i] * 2) + (copy[row + 1][col - 1][i] * 1) + (copy[row + 1][col][i] * 2) + (copy[row + 1][col + 1][i] * 1);
                temp /= 16;
                matrix[row][col][i] = temp;
            }
        }
    }
    display(matrix);
}

void sharpen(int matrix[][64][3], int matrixnum) {
    int kernal[3][3] = { {0,-1,0},
                      {-1,5,-1},
                      {0,-1,0}
    };

    int copy[64][64][3];                            //creating a temporary copy of the matrix so that we change the orignal neighbouring values, agar ye na banaya hota to changes values p operation perform hojata
    initialiser(copy, matrixnum);

    for (int row = 1; row < 63; row++) {
        for (int col = 1; col < 63; col++) {
            int temp = 0;
            for (int i = 0; i < 3; i++) {                        //calculating for alpha beta and gamma
                temp = (copy[row - 1][col - 1][i] * 0) + (copy[row - 1][col][i] * -1) + (copy[row - 1][col + 1][i] * 0) + (copy[row][col - 1][i] * -1) +
                    (copy[row][col][i] * 5) + (copy[row][col + 1][i] * -1) + (copy[row + 1][col - 1][i] * 0) + (copy[row + 1][col][i] * -1) + (copy[row + 1][col + 1][i] * 0);
                temp = temp > 255 ? 255 : temp;
                temp = temp < 0 ? 0 : temp;
                matrix[row][col][i] = temp;
            }
        }
    }
    display(matrix);
}

int analysis(int matrix[][64][3], int imgno, int matrix1[][64][3], int matrix2[][64][3], int matrix3[][64][3], int matrix4[][64][3], int matrix5[][64][3]) {
    while (true) {
        cout << endl << "-------------IMAGE ANALYSIS MENU-----------------" << endl;
        int choice;
        cout << "1=Main Menu" << endl << "2=Blur" << endl << "3=Sharpen" << endl << "4=Rotation by 90 degrees" << endl << "5=Contrast +" << endl << "6=Contrast -" << endl << "7=Brightness +" << endl << "8=Brightness -" << endl << "9=Desaturation(Grey scale)" << endl << "10=Reset" << endl;
        cout << "Enter Comand: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            return 0;
            break;
        }
        case 2: {
            blur(matrix, imgno);
            break;
        }
        case 3: {
            sharpen(matrix, imgno);
            break;
        }
        case 4: {
            rotation(matrix);
            break;
        }
        case 5: {
            contrast(matrix, '+');
            break;
        }
        case 6: {
            contrast(matrix, '-');
            break;
        }
        case 7: {
            brightness(matrix, '+');
            break;
        }
        case 8: {
            brightness(matrix, '-');
            break;
        }
        case 9: {
            monochrome(matrix);
            break;
        }
        case 10: {
            initialiser(matrix, imgno);
            display(matrix);
            break;
        }
        default: {
            cout << "Invalid Command";
            break;
        }
        }
    }
}