#ifndef AST_H
#define AST_H

#include <string>
#include <unordered_map>
#include <list>
#include <vector>
#include <ostream>

using namespace std;

class Visitor; 

// Operadores binarios soportados
enum BinaryOp { 
    PLUS_OP, 
    MINUS_OP, 
    MUL_OP, 
    DIV_OP,
    POW_OP,
    LE_OP,
    GT_OP,
    LE_EQ_OP,
    GE_OP,
    EQ_OP,
    NE_OP,
    AND_OP,
    OR_OP
};

// Clase abstracta Exp
class Exp {
public:
    virtual int  accept(Visitor* visitor) = 0;
    virtual ~Exp() = 0;  // Destructor puro → clase abstracta
    static string binopToChar(BinaryOp op);  // Conversión operador → string
};

// Expresión binaria
class BinaryExp : public Exp {
public:
    Exp* left;
    Exp* right;
    BinaryOp op;
    int accept(Visitor* visitor);
    BinaryExp(Exp* l, Exp* r, BinaryOp op);
    ~BinaryExp();

};

// Expresión numérica
class NumberExp : public Exp {
public:
    int value;
    int accept(Visitor* visitor);
    NumberExp(int v);
    ~NumberExp();
};

// Expresión identificador
class IdExp : public Exp {
public:
    string value;
    int accept(Visitor* visitor);
    IdExp(string v);
    ~IdExp();
};

// Expresión NOT unaria
class NotExp : public Exp {
public:
    Exp* e;
    int accept(Visitor* visitor);
    NotExp(Exp* e);
    ~NotExp();
};


class Stm{
public:
    virtual int accept(Visitor* visitor) = 0;
    virtual ~Stm() = 0;
};

class AssignStm: public Stm {
public:
    string id;
    Exp* e;
    AssignStm(string, Exp*);
    ~AssignStm();
    int accept(Visitor* visitor);
};

class PrintStm: public Stm {
public:
    Exp* e;
    PrintStm(Exp*);
    ~PrintStm();
    int accept(Visitor* visitor);
};

class IfStm: public Stm {
public:
    Exp* e;
    list<Stm*> cuerpo1;
    list<Stm*> cuerpo2;
    IfStm(){};
    ~IfStm(){};
    int accept(Visitor* visitor);
};

class WhileStm: public Stm {
public:
    Exp* e;
    list<Stm*> cuerpo;
    WhileStm(){};
    ~WhileStm(){};
    int accept(Visitor* visitor);
};

class BreakStm: public Stm {
public:
    BreakStm(){};
    ~BreakStm(){};
    int accept(Visitor* visitor);
};

class ReturnStm: public Stm {
public:
    Exp* e;
    ReturnStm(Exp* e) : e(e) {};
    ~ReturnStm(){};
    int accept(Visitor* visitor);
};

class DoWhileStm: public Stm {
public:
    Exp* e;
    list<Stm*> cuerpo;
    DoWhileStm(){};
    ~DoWhileStm(){};
    int accept(Visitor* visitor);
};

// Estructura para un case del switch
struct SwitchCase {
    int value;           // valor del case (número)
    list<Stm*> cuerpo;   // sentencias del case
};

class SwitchStm: public Stm {
public:
    Exp* e;                         // expresión a evaluar
    vector<SwitchCase> cases;        // lista de cases
    list<Stm*> defaultBody;          // cuerpo del default (puede estar vacío)
    bool hasDefault;
    SwitchStm() : hasDefault(false) {};
    ~SwitchStm(){};
    int accept(Visitor* visitor);
};


class Program{
public:
    list<string> varNames;
    list<Stm*> slist;
    Program();
    void add(Stm*);
    ~Program();
    int accept(Visitor* visitor);
};

#endif // AST_H
