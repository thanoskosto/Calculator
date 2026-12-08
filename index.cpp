#include <iostream>
using namespace std;

int main()
{
    cout << "Please enter expression (+,-,*,/)\n" << endl;
    int lval = 0;
    int rval = 0;
    cin>>lval;
    if(!cin){
        cout << ("no first operand");
    }
    for(char op; cin>>op;){
        if(op!=';'){
            cin>>rval;
        }
        if(!cin){
            cout << ("no second operand");
        }
        switch (op)
        {
        case '+':
            lval += rval;
            break;
        case '-':
            lval -= rval;
            break;
        case '*':
            lval *= rval;
            break;
        case '/':
            lval /= rval;
            break;
        default:
            cout << "\n Result " << lval << '\n';
            return 0;
        }
    }
    cout << "\n Bad expression" << endl;

}