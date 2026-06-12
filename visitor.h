#ifndef VISITOR_H
#define VISITOR_H
#include "ast.h"
#include <list>
#include <stack>

class BinaryExp;
class NumberExp;
class IdExp;
class NotExp;
class AssignStm;
class PrintStm;
class IfStm;
class WhileStm;
class BreakStm;
class ReturnStm;
class DoWhileStm;
class SwitchStm;
class Program;

class Visitor {
public:
    virtual int visit(BinaryExp* exp) = 0;
    virtual int visit(NumberExp* exp) = 0;
    virtual int visit(IdExp* exp) = 0;
    virtual int visit(NotExp* exp) = 0;
    virtual void visit(AssignStm* stm) = 0;
    virtual void visit(PrintStm* stm) = 0;
    virtual void visit(IfStm* stm) = 0;
    virtual void visit(WhileStm* stm) = 0;
    virtual void visit(BreakStm* stm) = 0;
    virtual void visit(ReturnStm* stm) = 0;
    virtual void visit(DoWhileStm* stm) = 0;
    virtual void visit(SwitchStm* stm) = 0;
};


class GencodeVisitor : public Visitor {
public:
    int contador = 1;           // contador de variables en la pila
    int labelCounter = 0;       // contador global de etiquetas para anidamiento

    // Pila de etiquetas de fin de loop para 'break'
    stack<string> breakLabels;

    unordered_map<string,int> posicion ;
    void gencode(Program* program);
    int visit(BinaryExp* exp) override;
    int visit(NumberExp* exp) override;
    int visit(IdExp* exp) override;
    int visit(NotExp* exp) override;
    void visit(AssignStm* stm) override;
    void visit(PrintStm* stm) override;
    void visit(IfStm* stm) override;
    void visit(WhileStm* stm) override;
    void visit(BreakStm* stm) override;
    void visit(ReturnStm* stm) override;
    void visit(DoWhileStm* stm) override;
    void visit(SwitchStm* stm) override;

    // Helper para generar etiquetas únicas
    string newLabel(const string& prefix);
};


#endif // VISITOR_H