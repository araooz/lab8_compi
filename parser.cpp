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

    // Parse: fun int main()
    match(Token::FUN);
    match(Token::INT_TYPE);
    match(Token::ID);  // "main"
    match(Token::LPAREN);
    match(Token::RPAREN);

    // Parse: var int a, b, c;
    if (match(Token::VAR)) {
        match(Token::INT_TYPE);
        if (match(Token::ID)) {
            p->varNames.push_back(previous->text);
        }
        while (match(Token::COMMA)) {
            if (match(Token::ID)) {
                p->varNames.push_back(previous->text);
            }
        }
        match(Token::SEMICOL);
    }

    // Parse body: stm (; stm)*
    p->add(parseStm());
    while(match(Token::SEMICOL)){
        p->add(parseStm());
    }

    // Parse: endfun
    match(Token::ENDFUN);

    if (!isAtEnd()) {
        throw runtime_error("Error sintáctico");
    }
    
    return p;
}

list<Stm*> Parser::parseBody() {
    list<Stm*> body;
    body.push_back(parseStm());
    while (match(Token::SEMICOL)) {
        // Check if next token can start a statement
        if (check(Token::ID) || check(Token::PRINT) || check(Token::IF) ||
            check(Token::WHILE) || check(Token::BREAK) || check(Token::DO) ||
            check(Token::SWITCH) || check(Token::RETURN)) {
            body.push_back(parseStm());
        } else {
            break;
        }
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
    else if (match(Token::DO)) {
        DoWhileStm* dostm = new DoWhileStm();
        dostm->cuerpo = parseBody();
        match(Token::DOWHILE);
        dostm->e = parseCE();
        match(Token::ENDDO);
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
            sc.cuerpo = parseBody();
            sw->cases.push_back(sc);
        }
        // Parsear default opcional
        if (match(Token::DEFAULT)) {
            sw->defaultBody = parseBody();
            sw->hasDefault = true;
        }
        match(Token::ENDSWITCH);
        return sw;
    }
    else if (match(Token::RETURN)) {
        match(Token::LPAREN);
        e = parseCE();
        match(Token::RPAREN);
        return new ReturnStm(e);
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
    else if (match(Token::NOT))
    {
        e = parseF();
        return new NotExp(e);
    }
    else {
        throw runtime_error("Error sintáctico");
    }
}
