
#include <iostream>
#include <bitset>
using namespace std;

bool Nand(bool a, bool b);
bool Or(bool a, bool b);
bool And(bool a, bool b);
bool Not(bool a);
bool Xor(bool a, bool b);
bool Nor(bool a, bool b) ;
bool half_adder(bool a, bool b, bool &carry_out);
bool full_adder(bool a, bool b, bool carry_in, bool &carry_out);
void Multiply(bitset<8> &a, bitset<8> &b, bool &carry_in, bool &carry_out,bool &Cflag, bitset<8> &rezultatas);
void Move(bitset<8> &b, bool cntr, bool &Cflag, bitset<8> &rezultatas);
void OneBitALU(bool a,bool b,bool &carry_in, bool &carry_out, bool M0, bool M1, bool ENA, bool ENB, bool &rez);
void EightBitAlu(bitset<8> &a,bitset<8> &b,bool &carry_in, bitset<8> D,bool cntr,bitset<8> &rezultatas, bool &Cflag,bool &F);
void plusOne(bitset<8> &b);
void minusOne(bitset<8> &b);
bool And_Trys(bool a, bool b,bool c);
bool Mux(bool r1, bool r2, bool r3, bool r4, bool M0, bool M1);
void Decoder(bitset<8> D, bitset <8> &A);
int main()
{
  
    bool carry_in=0;
    bool cntr=1;
    bitset<8> a={0b11111111};
    bitset<8> b={0b11111111};
    bitset <8> D;
    bitset <8> rezultatas;
    bool Cflag=0;
    bool F=0;
    cout<<"D: ";
    cin>>D;

    EightBitAlu(a,b,carry_in,D,cntr,rezultatas,Cflag,F);
    
    cout<<"Rezultatas: "<<rezultatas<<endl;
    cout<<"Cflag: "<<Cflag<<endl;
    cout<<"F: "<<F<<endl;
  
  return 0;
}

//not and
bool Nand(bool a, bool b)
{
  if (a==1 && b==1) return 0;
  else return 1;
}
// v
bool Or(bool a, bool b)
{
  return Nand(Nand(a, a), Nand(b, b));
}
//^
bool And(bool a, bool b)
{
  return Nand(Nand(a, b), Nand(a, b));
}
  //^3
bool And_Trys(bool a, bool b,bool c)
{
    return And(And(a, b), c);
}
              
// inversja
bool Not(bool a)
{
  return Nand(a, a);
}
//kiedy takie same to 0
bool Xor(bool a, bool b)
{
  return Nand(Nand(a, Nand(a, b)), Nand(b, Nand(a, b)));
}
// not v
bool Nor(bool a, bool b)
{
  return Nand(Nand(Nand(a, a), Nand(b, b)),Nand(Nand(a, a), Nand(b, b)));
}

bool half_adder(bool a, bool b, bool &carry_out)
{
  bool sum=Xor(a, b);
  carry_out=And(a, b);
  return sum;
}

bool full_adder(bool a, bool b, bool carry_in, bool &carry_out)
{
  bool carry_1=0, carry_2=0;
  bool sum1=half_adder(a, b, carry_1);
  bool sum2=half_adder(sum1, carry_in, carry_2);
  carry_out=Or(carry_1, carry_2);
  return sum2;
}
//Mux
bool Mux(bool r1, bool r2, bool r3, bool r4, bool M0, bool M1){
    return Or(Or(And_Trys(r1, Not(M0), Not(M1)),And_Trys(r2, Not(M0), M1)),Or(And_Trys(r3, M0, Not(M1)), And_Trys(r4, M0, M1)));
}

//oneBitAlu
void OneBitALU(bool a,bool b,bool &carry_in, bool &carry_out, bool M0, bool M1,  bool ENA, bool ENB,bool &rez){

    //ENA ENB
    a=And(a, ENA);
    b=And(b, ENB);
    //Mux
    rez= Mux(Not(a), Not(b), Xor(a,  b),full_adder(a, b, carry_in, carry_out), M0, M1);
}

//decoder
void Decoder(bitset<8> D, bitset <8> &A){
    A[0]=And_Trys(Not(D[2]),Not(D[1]),Not(D[0]));//000
    A[1]=And_Trys(Not(D[2]),Not(D[1]),D[0]);//001
    A[2]=And_Trys(Not(D[2]),D[1],Not(D[0]));//010
    A[3]=And_Trys(Not(D[2]),D[1],D[0]);//011
    A[4]=And_Trys(D[2],Not(D[1]),Not(D[0]));//100
    A[5]=And_Trys(D[2],Not(D[1]),D[0]);//101
    A[6]=And_Trys(D[2],D[1],Not(D[0]));//110
    A[7]=And_Trys(D[2],D[1],D[0]);//111
};


//eightBitAlu
void EightBitAlu(bitset<8> &a,bitset<8> &b,bool &carry_in, bitset<8> D,bool cntr, bitset<8> &rezultatas, bool &Cflag,bool &F){
    //variables
    bool carry;
    bitset<8> result;
    bool rez=0;
    bool carry_out=0;
    int kiek=0;
    bitset <8> A;
    
    //decoder
    Decoder(D,A);
    //!A
    if(A[1]){
        for (int i=0; i<8; i++){
        OneBitALU(a[i],b[i],carry,carry_out, 0, 0,1,0,rez);
        result[i]=rez;
        }
        //pridedam vieneta
        plusOne(result);
        rezultatas=result;
    }
    //A==B
    else if(A[2]){
        for (int i=0; i<8; i++){
    OneBitALU(a[i],b[i],carry,carry_out, 1, 0,1,1,rez);
        if(rez==1){
            kiek++;
        }
        rez=0;
    }
        if(kiek==0){
            F=1;
        }
    }
    //suma A+B
    else if(A[3]){
        
       carry=carry_in;
       for (int i=0; i<8; i++)
       {
         OneBitALU(a[i],b[i],carry,carry_out, 1, 1,1,1,rez);
         result[i]=rez;
         carry=carry_out;
       }
       if(carry==1){Cflag=1;}
       if(a[7]==0&&b[7]==0&&result[7]==1){
           Cflag=1;
       }
        rezultatas=result;

    }
    //A*B
    else if(A[4]){
        Multiply(a, b, carry, carry_out,Cflag,rezultatas);
    }
    //A->
    else if(A[5]){
        Move(a, cntr,Cflag,rezultatas);
      
    }
    //A-1
    else if(A[6]){
        minusOne(a);
        rezultatas=a;
    }
    //A-B
    else if(A[7]){
        carry=carry_in;
                   for (int i=0; i<8; i++)
                   {
                     OneBitALU(a[i],b[i],carry,carry_out, 1, 1,1,1,rez);
                     result[i]=rez;
                     carry=carry_out;
                   }
     
        rezultatas=result;
    }
    else {
        cout << "Wrong operation code or no operation"<<endl;
    }
}

void plusOne(bitset<8> &b){
    bool check=true;
    int i=0;
    while(check){
        b[i]=Not(b[i]);
        if(b[i]==1){
            check=false;
        }
        i++;

    }
}

void minusOne(bitset<8> &b){
    bool check=true;
    int i=0;
    while(check){
        if(b[i]==1){
            check=false;
        }
        b[i]=Not(b[i]);
        i++;
    }
}

void Move(bitset<8> &b, bool cntr, bool &Cflag, bitset<8> &rezultatas)
{
  bitset<8> result;
    if(cntr==1){
       result = b >> 1;
    }
    else{
        result = b << 1;
    }
    rezultatas=result;
    if(b.count()!=result.count()){
        Cflag=1;
    }
    else{Cflag=0;}
    
}

void Multiply(bitset<8> &a, bitset<8> &b, bool &carry_in, bool &carry_out,bool &Cflag, bitset<8> &rezultatas)
{
  bitset<16> result;
    
  bool carry=0;
  for (int i=0; i<8; i++)
  {
    if(b[i]==1)
    {
      for (int j=i; j<16; j++)
      {
        result[j]=full_adder(result[j], a[j-i], carry, carry_out);
        carry=carry_out;
      }
    }
  }
    int count=0;

    for(int i=7;i>=0;i--){
        rezultatas[i]=result[i];
        if(result[i]==1){
            count++;
        }
    }

    if(result.count()!=count){
        Cflag=1;
    }
    else{Cflag=0;}

}
