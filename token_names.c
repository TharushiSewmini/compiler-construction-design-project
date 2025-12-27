#include "testparser.tab.h"
const char* get_token_name(int token) {
    switch(token) {
        
        case STRING_TOKEN: return "STRING";
        case ELSE_TOKEN: return "ELSE";
        case INTEGER_TOKEN: return "INTEGER";
        case SELF_TOKEN: return "SELF";
        case FLOAT_TOKEN: return "FLOAT";
        case ISA_TOKEN: return "ISA";
        case CONSTRUCT_TOKEN: return "CONSTRUCT";
        case FUNC_TOKEN: return "FUNC";
        case PRIVATE_TOKEN: return "PRIVATE";
        case THEN_TOKEN: return "THEN";
        case IF_TOKEN: return "IF";
        case PUBLIC_TOKEN: return "PUBLIC";
        case LOCAL_TOKEN: return "LOCAL";
        case IMPLEMENT_TOKEN: return "IMPLEMENT";
        case READ_TOKEN: return "READ";
        case VOID_TOKEN: return "VOID";
        case AND_TOKEN: return "AND";
        case CLASS_TOKEN: return "CLASS";
        case OR_TOKEN: return "OR";
        case RETURN_TOKEN: return "RETURN";
        case WHILE_TOKEN: return "WHILE";
        case ATTRIBUTE_TOKEN: return "ATTRIBUTE";
        case WRITE_TOKEN: return "WRITE";
        case NOT_TOKEN: return "NOT";
        
        // Operators
        case ASSIGN_OP: return "ASSIGN (:=)";
        case EQ_OP: return "EQUAL (==)";
        case NE_OP: return "NOT_EQUAL (<>)";
        case LE_OP: return "LESS_EQUAL (<=)";
        case GE_OP: return "GREATER_EQUAL (>=)";
        case LT_OP: return "LESS_THAN (<)";
        case GT_OP: return "GREATER_THAN (>)";
        case PLUS_OP: return "PLUS (+)";
        case MINUS_OP: return "MINUS (-)";
        case MUL_OP: return "MULTIPLY (*)";
        case DIV_OP: return "DIVIDE (/)";
        case ARROW: return "ARROW (=>)";
        
        // Literals
        case INTEGER_CONSTANT: return "INTEGER_LITERAL";
        case FLOATING_POINT_CONSTANT: return "FLOAT_LITERAL";
        case STRING_CONSTANT: return "STRING_LITERAL";
        case IDENTIFIER: return "IDENTIFIER";
        
        // Delimiters
        case LPAREN: return "LPAREN (";
        case RPAREN: return "RPAREN )";
        case LBRACE: return "LBRACE {";
        case RBRACE: return "RBRACE }";
        case LBRACKET: return "LBRACKET [";
        case RBRACKET: return "RBRACKET ]";
        case SEMICOLON: return "SEMICOLON ;";
        case COMMA: return "COMMA ,";
        case DOT: return "DOT .";
        case COLON: return "COLON :";
        
        // Error token
        case ERROR_TOKEN: return "ERROR";
        
        default:
            return "UNKNOWN";
    }
}