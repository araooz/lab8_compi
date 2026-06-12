#include <iostream>
#include "ast.h"
#include "visitor.h"
#include <unordered_map>
using namespace std;
unordered_map<std::string, int> memoria;
///////////////////////////////////////////////////////////////////////////////////
int BinaryExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int NumberExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int IdExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int NotExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int AssignStm::accept(Visitor* visitor) {
    visitor->visit(this);
    return 0;
}

int PrintStm::accept(Visitor* visitor) {
    visitor->visit(this);
    return 0;
}


int WhileStm::accept(Visitor* visitor) {
    visitor->visit(this);
    return 0;
}

int IfStm::accept(Visitor* visitor) {
    visitor->visit(this);
    return 0;
}

int BreakStm::accept(Visitor* visitor) {
    visitor->visit(this);
    return 0;
}

int ReturnStm::accept(Visitor* visitor) {
    visitor->visit(this);
    return 0;
}

int DoWhileStm::accept(Visitor* visitor) {
    visitor->visit(this);
    return 0;
}

int SwitchStm::accept(Visitor* visitor) {
    visitor->visit(this);
    return 0;
}

int Program::accept(Visitor* visitor) {
    // no se usa directamente, se usa gencode
    return 0;
}
////////////////////////////////////////////////////////////////////

// Helper: genera etiquetas únicas con un prefijo
string GencodeVisitor::newLabel(const string& prefix) {
    return prefix + to_string(labelCounter++);
}

int GencodeVisitor::visit(BinaryExp* exp) {
    exp->left->accept(this);
    cout << " pushq %rax" << endl;
    exp->right->accept(this);
    switch(exp->op) {
        case PLUS_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rax" << endl;
            cout << " addq %rcx, %rax" << endl;
            break;
        }
        case MINUS_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rax" << endl;
            cout << " subq %rcx, %rax" << endl;
            break;
        }
        case MUL_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rax" << endl;
            cout << " imulq %rcx, %rax" << endl;
            break;
        }
        case DIV_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rax" << endl;
            cout << " cqto" << endl;
            cout << " idivq %rcx" << endl;
            break;
        }
        case POW_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rbx" << endl;
            cout << " movq $1, %rax" << endl;
            string loopLbl = newLabel("pow_loop");
            string endLbl = newLabel("pow_end");
            cout << loopLbl << ":" << endl;
            cout << " cmpq $0, %rcx" << endl;
            cout << " je " << endLbl << endl;
            cout << " imulq %rbx, %rax" << endl;
            cout << " decq %rcx" << endl;
            cout << " jmp " << loopLbl << endl;
            cout << endLbl << ":" << endl;
            break;
        }
        // Operadores de relación
        case LE_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rax" << endl;
            cout << " cmpq %rcx, %rax" << endl;
            cout << " movq $0, %rax" << endl;
            cout << " setl %al" << endl;
            cout << " movzbq %al, %rax" << endl;
            break;
        }
        case GT_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rax" << endl;
            cout << " cmpq %rcx, %rax" << endl;
            cout << " movq $0, %rax" << endl;
            cout << " setg %al" << endl;
            cout << " movzbq %al, %rax" << endl;
            break;
        }
        case LE_EQ_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rax" << endl;
            cout << " cmpq %rcx, %rax" << endl;
            cout << " movq $0, %rax" << endl;
            cout << " setle %al" << endl;
            cout << " movzbq %al, %rax" << endl;
            break;
        }
        case GE_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rax" << endl;
            cout << " cmpq %rcx, %rax" << endl;
            cout << " movq $0, %rax" << endl;
            cout << " setge %al" << endl;
            cout << " movzbq %al, %rax" << endl;
            break;
        }
        case EQ_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rax" << endl;
            cout << " cmpq %rcx, %rax" << endl;
            cout << " movq $0, %rax" << endl;
            cout << " sete %al" << endl;
            cout << " movzbq %al, %rax" << endl;
            break;
        }
        case NE_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rax" << endl;
            cout << " cmpq %rcx, %rax" << endl;
            cout << " movq $0, %rax" << endl;
            cout << " setne %al" << endl;
            cout << " movzbq %al, %rax" << endl;
            break;
        }
        // Operadores lógicos: bitwise simple
        case AND_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rax" << endl;
            cout << " andq %rcx, %rax" << endl;
            break;
        }
        case OR_OP: {
            cout << " movq %rax, %rcx" << endl;
            cout << " popq %rax" << endl;
            cout << " orq %rcx, %rax" << endl;
            break;
        }
        default:
            cout << "Operador desconocido" << endl;
    }
    return 0;
}

int GencodeVisitor::visit(NumberExp* exp) {
    cout << " movq $" << exp->value << ", %rax" << endl; 
    return 0;
}

int GencodeVisitor::visit(IdExp* exp) {
    cout << " movq " << posicion[exp->value] * -8 << "(%rbp), %rax" << endl;
    return 0;
}

int GencodeVisitor::visit(NotExp* exp) {
    int id = labelCounter++;
    exp->e->accept(this);
    cout << " cmpq $0, %rax" << endl;
    cout << " je not_true_" << id << endl;
    cout << " movq $0, %rax" << endl;
    cout << " jmp not_end_" << id << endl;
    cout << "not_true_" << id << ":" << endl;
    cout << " movq $1, %rax" << endl;
    cout << "not_end_" << id << ":" << endl;
    return 0;
}

void GencodeVisitor::visit(AssignStm* stm) {
    if(posicion.find(stm->id) == posicion.end()){
        posicion[stm->id] = contador;
        contador++;
    }
    stm->e->accept(this);
    cout << " movq %rax, " << -8 * posicion[stm->id] << "(%rbp)" << endl;
    
}

void GencodeVisitor::visit(PrintStm* stm) {
    stm->e->accept(this);
    cout << " movq %rax, %rsi" << endl;
    cout << " leaq print_fmt(%rip), %rdi" << endl;
    cout << " movq $0, %rax" << endl;
    cout << " call printf@PLT" << endl;
}

void GencodeVisitor::gencode(Program* program){
    // Pre-populate variable positions from declarations
    for (auto& v : program->varNames) {
        if (posicion.find(v) == posicion.end()) {
            posicion[v] = contador;
            contador++;
        }
    }
    int stackSize = (contador - 1) * 8;

    cout << ".data" << endl;
    cout << "print_fmt: .string \"%ld \\n\"" << endl;
    cout << endl;
    cout << ".text" << endl;
    cout << endl;
    cout << ".globl main" << endl;
    cout << "main:" << endl;
    cout << " pushq %rbp" << endl;
    cout << " movq %rsp, %rbp" << endl;
    cout << " subq $" << stackSize << ", %rsp" << endl;
    for(auto i:program->slist){
        i->accept(this);
    }
    cout << ".end_main:" << endl;
    cout << " leave" << endl;
    cout << " ret" << endl;
    cout << endl;
    cout << ".section .note.GNU-stack,\"\",@progbits" << endl;
};

// IF con etiquetas únicas para soportar anidamiento
void GencodeVisitor::visit(IfStm* stm ) { 
    int id = labelCounter++;
    string elseLbl = "else_" + to_string(id);
    string endifLbl = "endif_" + to_string(id);

    stm->e->accept(this);
    cout << " cmpq $0, %rax" << endl;
    cout << " je " << elseLbl << endl;
    for(auto i: stm->cuerpo1){
        i->accept(this);
    }
    cout << " jmp " << endifLbl << endl;
    cout << elseLbl << ":" << endl;
    for(auto i: stm->cuerpo2){
        i->accept(this);
    }
    cout << endifLbl << ":" << endl;
}

void GencodeVisitor::visit(WhileStm* stm) {
    int id = labelCounter++;
    string whileLbl = "while_" + to_string(id);
    string endwhileLbl = "endwhile_" + to_string(id);

    breakLabels.push(endwhileLbl);

    cout << whileLbl << ":" << endl;
    stm->e->accept(this);
    cout << " cmpq $0, %rax" << endl;  
    cout << " je " << endwhileLbl << endl;
    for(auto i: stm->cuerpo){
        i->accept(this);
    }
    cout << " jmp " << whileLbl << endl;
    cout << endwhileLbl << ":" << endl;

    breakLabels.pop();
}

void GencodeVisitor::visit(BreakStm* stm) {
    if (breakLabels.empty()) {
        cerr << "Error: break fuera de un loop" << endl;
        return;
    }
    cout << " jmp " << breakLabels.top() << endl;
}

void GencodeVisitor::visit(ReturnStm* stm) {
    stm->e->accept(this);
    cout << " jmp .end_main" << endl;
}

void GencodeVisitor::visit(DoWhileStm* stm) {
    int id = labelCounter++;
    string doLbl = "dowhile_" + to_string(id);
    string enddoLbl = "endwhile_" + to_string(id);

    // Registrar la etiqueta de fin para 'break'
    breakLabels.push(enddoLbl);

    cout << doLbl << ":" << endl;
    for(auto i: stm->cuerpo){
        i->accept(this);
    }
    stm->e->accept(this);
    cout << " cmpq $0, %rax" << endl;
    cout << " jne " << doLbl << endl;
    cout << enddoLbl << ":" << endl;

    breakLabels.pop();
}

void GencodeVisitor::visit(SwitchStm* stm) {
    int id = labelCounter++;
    string endSwitchLbl = "endswitch_" + to_string(id);

    breakLabels.push(endSwitchLbl);

    stm->e->accept(this);
    cout << " movq %rax, %r10" << endl;

    vector<string> caseLabels;
    for (size_t i = 0; i < stm->cases.size(); i++) {
        caseLabels.push_back("case_" + to_string(id) + "_" + to_string(stm->cases[i].value));
    }
    string defaultLbl = "default_" + to_string(id);

    // Jump table
    for (size_t i = 0; i < stm->cases.size(); i++) {
        cout << " movq $" << stm->cases[i].value << ", %rax" << endl;
        cout << " cmpq %rax, %r10" << endl;
        cout << " je " << caseLabels[i] << endl;
    }

    if (stm->hasDefault) {
        cout << " jmp " << defaultLbl << endl;
    } else {
        cout << " jmp " << endSwitchLbl << endl;
    }

    // Case bodies
    for (size_t i = 0; i < stm->cases.size(); i++) {
        cout << caseLabels[i] << ":" << endl;
        for (auto s : stm->cases[i].cuerpo) {
            s->accept(this);
        }
        // Fallthrough guard: always emit jmp to endswitch
        cout << " jmp " << endSwitchLbl << endl;
    }

    // Default body
    if (stm->hasDefault) {
        cout << defaultLbl << ":" << endl;
        for (auto s : stm->defaultBody) {
            s->accept(this);
        }
    }

    cout << endSwitchLbl << ":" << endl;

    breakLabels.pop();
}