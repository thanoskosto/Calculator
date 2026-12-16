#include <iostream>
#include <string>

using namespace std;

const char number = '8';
const char quit   = 'q';
const char print  = ';';
const string prompt = "> ";
const string result = "= ";

class Token {
public:
    char kind;
    double value;

    Token(char ch) : kind(ch), value(0) {}
    Token(char ch, double val) : kind(ch), value(val) {}
};


class Token_stream {
private:
    bool full;
    Token buffer;

public:
    Token_stream() : full(false), buffer(0) {}

    void putback(Token t) {
        if (full) {
            throw string("putback() se gemato buffer");
        }
        buffer = t;
        full = true;
    }

    Token get() {
        if (full) {
            full = false;
            return buffer;
        }

        char ch;
        cin >> ch;

        if (!cin) {
            return Token(quit);
        }

        switch (ch) {
            case print:
            case quit:
            case '(':
            case ')':
            case '+':
            case '-':
            case '*':
            case '/':
            case '%':
                return Token(ch);

            case '.':
            case '0': case '1': case '2': case '3': case '4':
            case '5': case '6': case '7': case '8': case '9': {
                cin.putback(ch);
                double val;
                cin >> val;
                return Token(number, val);
            }
            default:
                throw string("Agnostos xarakthras'") + ch + "'";
        }
    }

    void ignore(char c) {
        if (full && c == buffer.kind) {
            full = false;
            return;
        }
        full = false;

        char ch = 0;
        while (cin >> ch) {
            if (ch == c) return;
        }
    }
};

class Calculator {
private:
    Token_stream ts;

    double primary() {
        Token t = ts.get();
        switch (t.kind) {
            case '(': {
                double d = expression();
                t = ts.get();
                if (t.kind != ')') {
                    ts.putback(t);
                    throw string("anamenetai o xarakthras ')'");
                }
                return d;
            }
            case number:
                return t.value;
            case '-':
                return -primary();
            case '+':
                return primary();
            default:
                ts.putback(t);
                throw string("exeis mperdeuti file");
        }
    }

    double term() {
        double left = primary();
        Token t = ts.get();

        while (true) {
            switch (t.kind) {
                case '*':
                    left *= primary();
                    t = ts.get();
                    break;
                case '/': {
                    double d = primary();
                    if (d == 0) {
                        throw string("diairesi me to miden");
                    }
                    left /= d;
                    t = ts.get();
                    break;
                }
                case '%': {
                    double d = primary();
                    int i1 = (int)left; 
                    int i2 = (int)d;
                    if (i1 != left || i2 != d) {
                        throw string("to % orizetai mono gia int(akeraious)");
                    }
                    if (i2 == 0) {
                        throw string("diairesi me to miden");
                    }
                    left = i1 % i2;
                    t = ts.get();
                    break;
                }
                default:
                    ts.putback(t);
                    return left;
            }
        }
    }

    double expression() {
        double left = term();
        Token t = ts.get();

        while (true) {
            switch (t.kind) {
                case '+':
                    left += term();
                    t = ts.get();
                    break;
                case '-':
                    left -= term();
                    t = ts.get();
                    break;
                default:
                    ts.putback(t);
                    return left;
            }
        }
    }

    void clean_up_mess() {
        ts.ignore(print);
    }

public:
    void calculate() {
        while (cin) {
            try {
                cout << prompt;
                Token t = ts.get();

                while (t.kind == print) {
                    t = ts.get();
                }
                if (t.kind == quit) {
                    return;
                }

                ts.putback(t);
                double val = expression();

                t = ts.get();
                if (t.kind != print) {
                    ts.putback(t);
                    throw string("perimeno ';'");
                }

                cout << result << val << '\n';
            }
            catch (string& msg) {
                cerr << "Error: " << msg << '\n';
                clean_up_mess();
            }
        }
    }
};

int main() {
    Calculator calc;
    calc.calculate();
    return 0;
}