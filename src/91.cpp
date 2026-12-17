#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <iomanip>
#include <windows.h>
using namespace std;

class Matrix {
    int m, n;
    vector<vector<double>> a;
    static constexpr double eps = 1e-10;
    void check(bool ok) const {
        if (!ok) throw invalid_argument("Несовместимые размеры");
    }
    static Matrix unit(int n) {
        Matrix e(n,n);
        for(int i=0;i<n;i++) e.a[i][i]=1;
        return e;
    }
    // Исключение с выбором ведущей строки
    double reduce(Matrix *inv) const {
        check(m==n);
        auto b=a;
        double det=1;
        for(int k=0;k<n;k++){
            int p=k;
            for(int i=k+1;i<n;i++)
                if(abs(b[i][k])>abs(b[p][k])) p=i;
            if(b[p][k]==0){
                if(inv) throw domain_error("Вырожденная матрица");
                return 0;
            }
            if(p!=k){
                swap(b[p],b[k]);
                if(inv) swap(inv->a[p],inv->a[k]);
                det=-det;
            }
            double d=b[k][k];
            det*=d;
            for(int j=0;j<n;j++){
                b[k][j]/=d;
                if(inv) inv->a[k][j]/=d;
            }
            for(int i=0;i<n;i++) if(i!=k){
                double f=b[i][k];
                for(int j=0;j<n;j++){
                    b[i][j]-=f*b[k][j];
                    if(inv) inv->a[i][j]-=f*inv->a[k][j];
                }
            }
        }
        return det;
    }
public:
    Matrix(int r=1,int c=1):m(r),n(c){
        if(r<1 || c<1 || r>100 || c>100)
            throw invalid_argument("Размеры от 1 до 100");
        a.assign(m,vector<double>(n));
    }
    friend istream& operator>>(istream& in,Matrix& x){
        int r,c;
        if(!(in>>r>>c)) return in;
        Matrix t(r,c);
        for(auto& row:t.a) for(double& v:row)
            if(!(in>>v)) return in;
        x=t;
        return in;
    }
    friend ostream& operator<<(ostream& out,const Matrix& x){
        for(auto& row:x.a){
            for(double v:row) out<<v<<" ";
            out<<"\n";
        }
        return out;
    }
    Matrix operator+(const Matrix& b) const {
        check(m==b.m && n==b.n);
        Matrix t=*this;
        for(int i=0;i<m;i++) for(int j=0;j<n;j++)
            t.a[i][j]+=b.a[i][j];
        return t;
    }
    Matrix operator*(double x) const {
        Matrix t=*this;
        for(auto& row:t.a) for(double& v:row) v*=x;
        return t;
    }
    Matrix operator-(const Matrix& b) const {return *this+b*(-1);}
    // Строка левой матрицы умножается на столбец правой
    Matrix operator*(const Matrix& b) const {
        check(n==b.m);
        Matrix t(m,b.n);
        for(int i=0;i<m;i++) for(int j=0;j<b.n;j++)
            for(int k=0;k<n;k++) t.a[i][j]+=a[i][k]*b.a[k][j];
        return t;
    }
    Matrix operator/(double x) const {
        if(x==0) throw domain_error("Деление на ноль");
        Matrix t=*this;
        for(auto& row:t.a) for(double& v:row) v/=x;
        return t;
    }
    Matrix operator/(const Matrix& b) const {return *this*b.inverse();}
    Matrix& operator+=(const Matrix& b){return *this=*this+b;}
    Matrix& operator-=(const Matrix& b){return *this=*this-b;}
    Matrix& operator*=(const Matrix& b){return *this=*this*b;}
    Matrix& operator/=(const Matrix& b){return *this=*this/b;}
    Matrix& operator*=(double x){return *this=*this*x;}
    Matrix& operator/=(double x){return *this=*this/x;}
    bool operator==(const Matrix& b) const {
        if(m!=b.m || n!=b.n) return false;
        for(int i=0;i<m;i++) for(int j=0;j<n;j++)
            if(abs(a[i][j]-b.a[i][j])>eps) return false;
        return true;
    }
    bool operator!=(const Matrix& b) const {return !(*this==b);}
    Matrix transpose() const {
        Matrix t(n,m);
        for(int i=0;i<m;i++) for(int j=0;j<n;j++) t.a[j][i]=a[i][j];
        return t;
    }
    double determinant() const {return reduce(nullptr);}
    Matrix inverse() const {
        Matrix t=unit(n);
        reduce(&t);
        return t;
    }
    // Двоичное возведение в целую степень
    Matrix power(int k) const {
        check(square());
        Matrix b=k<0?inverse():*this, t=unit(n);
        long long s=abs((long long)k);
        while(s){
            if(s%2) t*=b;
            s/=2;
            if(s) b*=b;
        }
        return t;
    }
    double norm() const {
        double s=0;
        for(auto& row:a) for(double v:row) s=hypot(s,v);
        return s;
    }
    bool square() const {return m==n;}
    bool zero() const {return *this==Matrix(m,n);}
    bool identity() const {return square() && *this==unit(n);}
    bool symmetric() const {return square() && *this==transpose();}
    bool upper() const {
        if(!square()) return false;
        for(int i=1;i<n;i++) for(int j=0;j<i;j++)
            if(abs(a[i][j])>eps) return false;
        return true;
    }
    bool lower() const {return transpose().upper();}
    bool diagonal() const {return upper() && lower();}
};
template<class T> T read(){
    T v;
    if(!(cin>>v)) throw runtime_error("Ошибка ввода");
    return v;
}
int main(){
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    Matrix a,b;
    cout<<setprecision(10)
        <<"1 ввод A, 2 ввод B (строки, столбцы, элементы по строкам)\n"
        <<"3 вывод A и B, 4 +, 5 -, 6 *, 7 /, 8 * число, 9 / число\n"
        <<"10 +=, 11 -=, 12 *=, 13 /=, 14 *= число, 15 /= число\n"
        <<"16 == и !=, 17 обратная, 18 транспонирование, 19 степень\n"
        <<"20 определитель, 21 норма, 22 типы, 0 выход\n";
    int op;
    while(cout<<"Команда: " && cin>>op && op){
        try {
            if(op==1 || op==2) cout<<"Введите размеры и элементы: ";
            if(op==8 || op==9 || op==14 || op==15) cout<<"Число: ";
            switch(op){
                case 1: a=read<Matrix>(); break;
                case 2: b=read<Matrix>(); break;
                case 3: cout<<"A:\n"<<a<<"B:\n"<<b; break;
                case 4: cout<<a+b; break;
                case 5: cout<<a-b; break;
                case 6: cout<<a*b; break;
                case 7: cout<<a/b; break;
                case 8: cout<<a*read<double>(); break;
                case 9: cout<<a/read<double>(); break;
                case 10: cout<<(a+=b); break;
                case 11: cout<<(a-=b); break;
                case 12: cout<<(a*=b); break;
                case 13: cout<<(a/=b); break;
                case 14: cout<<(a*=read<double>()); break;
                case 15: cout<<(a/=read<double>()); break;
                case 16: cout<<"A == B: "<<(a==b)
                             <<", A != B: "<<(a!=b)<<"\n"; break;
                case 17: cout<<a.inverse(); break;
                case 18: cout<<a.transpose(); break;
                case 19: cout<<"Целая степень: ";
                         cout<<a.power(read<int>()); break;
                case 20: cout<<a.determinant()<<"\n"; break;
                case 21: cout<<a.norm()<<"\n"; break;
                case 22:
                    cout<<"Квадратная "<<a.square()
                        <<", диагональная "<<a.diagonal()
                        <<", нулевая "<<a.zero()
                        <<", единичная "<<a.identity()
                        <<", симметрическая "<<a.symmetric()
                        <<", верхняя треугольная "<<a.upper()
                        <<", нижняя треугольная "<<a.lower()<<"\n";
                    break;
                default: cout<<"Нет такой команды\n";
            }
        } catch(const exception& e){
            cout<<e.what()<<"\n";
            if(cin.eof()) break;
            cin.clear();
            cin.ignore(100000,'\n');
        }
    }
}
