#include <iostream>
#include <stdexcept>
#include "token.h"
#include "scanner.h"
#include "ast.h"
#include "parser.h"

using namespace std;

// =============================
// Métodos de la clase Parser
// =============================

Parser::Parser(Scanner* sc) : scanner(sc) {
    previous = nullptr;
    current = scanner->nextToken();
    if (current->type == Token::ERR) {
        throw runtime_error("Error léxico");
    }
}

bool Parser::match(Token::Type ttype) {
    if (check(ttype)) {
        advance();
        return true;
    }
    return false;
}

bool Parser::check(Token::Type ttype) {
    if (isAtEnd()) return false;
    return current->type == ttype;
}

bool Parser::advance() {
    if (!isAtEnd()) {
        Token* temp = current;
        if (previous) delete previous;
        current = scanner->nextToken();
        previous = temp;

        if (check(Token::ERR)) {
            throw runtime_error("Error lexico");
        }
        return true;
    }
    return false;
}

bool Parser::isAtEnd() {
    return (current->type == Token::END);
}


// =============================
// Reglas gramaticales
// =============================

Program* Parser::parseProgram() {
    Program* p = new Program();
    p->add(parseStm());
    while(match(Token::SEMICOL)){
        p->add(parseStm());
    }
    if (!isAtEnd()) {
        throw runtime_error("Error sintáctico");
    }
    
    cout << "Parseo exitoso" << endl;
    return p;
}

list<Stm*> Parser::parseBody() {
    list<Stm*> body;
    body.push_back(parseStm());
    while (match(Token::SEMICOL)) {
        body.push_back(parseStm());
    }
    return body;
}

Stm* Parser::parseStm() {
    Stm* a;
    Exp* e;
    string variable;
    if(match(Token::ID)){
        variable = previous->text;
        match(Token::ASSIGN);
        e = parseCE();
        return new AssignStm(variable,e);
    }
    else if(match(Token::PRINT)){
        match(Token::LPAREN);
        e = parseCE();
        match(Token::RPAREN);
        return new PrintStm(e);
    }
    else if (match(Token::IF)) {
        IfStm* ifstm = new IfStm();
        ifstm->e = parseCE();
        match(Token::THEN);
        ifstm->cuerpo1 = parseBody();
        if (match(Token::ELSE)) {
            ifstm->cuerpo2 = parseBody();
        }
        match(Token::ENDIF);
        return ifstm;
    }
    else if (match(Token::WHILE)) {
        WhileStm* whilestm = new WhileStm();
        whilestm->e = parseCE();
        match(Token::DO);
        whilestm->cuerpo = parseBody();
        match(Token::ENDWHILE);
        return whilestm;
    }
    else if (match(Token::BREAK)) {
        return new BreakStm();
    }
    else if (match(Token::DOWHILE)) {
        DoWhileStm* dostm = new DoWhileStm();
        dostm->cuerpo = parseBody();
        match(Token::ENDDO);
        dostm->e = parseCE();
        return dostm;
    }
    else if (match(Token::SWITCH)) {
        SwitchStm* sw = new SwitchStm();
        sw->e = parseCE();
        // Parsear cases
        while (match(Token::CASE)) {
            SwitchCase sc;
            if (!match(Token::NUM)) {
                throw runtime_error("Error sintáctico: se esperaba un número después de case");
            }
            sc.value = stoi(previous->text);
            match(Token::COLON);
            sc.cuerpo = parseBody();
            sw->cases.push_back(sc);
        }
        // Parsear default opcional
        if (match(Token::DEFAULT)) {
            match(Token::COLON);
            sw->defaultBody = parseBody();
            sw->hasDefault = true;
        }
        match(Token::ENDSWITCH);
        return sw;
    }

    else{
        throw runtime_error("Error sintáctico");
    }
    return a;
}

Exp* Parser::parseCE() {
    return parseLE();
}

// LE → LA ('||' LA)*
Exp* Parser::parseLE() {
    Exp* l = parseLA();
    while (match(Token::OR)) {
        Exp* r = parseLA();
        l = new BinaryExp(l, r, OR_OP);
    }
    return l;
}

// LA → RE ('&&' RE)*
Exp* Parser::parseLA() {
    Exp* l = parseRE();
    while (match(Token::AND)) {
        Exp* r = parseRE();
        l = new BinaryExp(l, r, AND_OP);
    }
    return l;
}

// RE → BE (('<' | '>' | '<=' | '>=' | '==' | '!=') BE)?
Exp* Parser::parseRE() {
    Exp* l = parseBE();
    if (match(Token::LE) || match(Token::GT) || match(Token::LE_EQ) || 
        match(Token::GE) || match(Token::EQ) || match(Token::NE)) {
        BinaryOp op;
        if (previous->type == Token::LE)       op = LE_OP;
        else if (previous->type == Token::GT)  op = GT_OP;
        else if (previous->type == Token::LE_EQ) op = LE_EQ_OP;
        else if (previous->type == Token::GE)  op = GE_OP;
        else if (previous->type == Token::EQ)  op = EQ_OP;
        else                                   op = NE_OP;
        Exp* r = parseBE();
        l = new BinaryExp(l, r, op);
    }
    return l;
}

Exp* Parser::parseBE() {
    Exp* l = parseE();
    while (match(Token::PLUS) || match(Token::MINUS)) {
        BinaryOp op;
        if (previous->type == Token::PLUS){
            op = PLUS_OP;
        }
        else{
            op = MINUS_OP;
        }
        Exp* r = parseE();
        l = new BinaryExp(l, r, op);
    }
    return l;
}

Exp* Parser::parseE() {
    Exp* l = parseT();
    while (match(Token::MUL) || match(Token::DIV)) {
        BinaryOp op;
        if (previous->type == Token::MUL){
            op = MUL_OP;
        }
        else{
            op = DIV_OP;
        }
        Exp* r = parseT();
        l = new BinaryExp(l, r, op);
    }
    return l;
}

Exp* Parser::parseT() {
    Exp* l = parseF();
    if (match(Token::POW)) {
        BinaryOp op = POW_OP;
        Exp* r = parseF();
        l = new BinaryExp(l, r, op);
    }
    return l;
}

Exp* Parser::parseF() {
    Exp* e; 
    if (match(Token::NUM)) {
        return new NumberExp(stoi(previous->text));
    } 
    else if (match(Token::LPAREN))
    {
        e = parseCE();
        match(Token::RPAREN);
        return e;
    }

    else if (match(Token::ID))
    {   
        return new IdExp(previous->text);
    }
    else {
        throw runtime_error("Error sintáctico");
    }
}
