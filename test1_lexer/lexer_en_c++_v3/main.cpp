#include <string>
#include <iostream>
#include <vector>

enum class TokenType{
    Number,
    Plus,
    Minus,
    Slash,
    Star,
    Lparen,
    Rparen,
    Identifier,
    End
};

struct Token{
    TokenType type;
    int value;
    std::string text;
};

class Lexer{
    private:
        std::string source;
        size_t i;

        char peek();
        char advance();
    public:
        Lexer(std::string src);
        std::vector<Token> Tokenizer();
};

Lexer::Lexer(std::string src){
    this->i = 0;
    this->source = src;
}

char Lexer::peek(){
    if(i >= source.size()) return '\0';
    return source[i];
}

char Lexer::advance(){
    char c = peek();
    i++;
    return c;
}

std::vector<Token> Lexer::Tokenizer(){
    std::vector<Token> tokens;

    while(peek() != '\0'){
        char c = peek();

        if(c == ' '){
            advance();
        }else if(c >= '0' && c <= '9'){
            int value = 0;
            while(peek() >= '0' && peek() <= '9'){
                value = value * 10 + (advance() - '0');
            }
            tokens.push_back({TokenType::Number, value, ""});
        }else if(c == '_' || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')){
            std::string texte = "";
            while(peek() == '_' || (peek() >= 'a' && peek() <= 'z') || (peek() >= 'A' && peek() <= 'Z') || (peek() >= '0' && peek() <= '9') && peek() != ' '){
                texte = texte + advance();
            }
            tokens.push_back({TokenType::Identifier, 0, texte});
        }else if(c == '+'){
            tokens.push_back({TokenType::Plus, 0, ""});
            advance();
        }else if(c == '-'){
            tokens.push_back({TokenType::Minus, 0, ""});
            advance();
        }else if(c == '*'){
            tokens.push_back({TokenType::Star, 0, ""});
            advance();
        }else if(c == '/'){
            tokens.push_back({TokenType::Slash, 0, ""});
            advance();
        }else if(c == '('){
            tokens.push_back({TokenType::Lparen, 0, ""});
            advance();
        }else if(c == ')'){
            tokens.push_back({TokenType::Rparen, 0, ""});
            advance();
        }else{
            std::cout << "Caractère inconnu: (" << c << ")";
            advance();
        }
    }
    tokens.push_back({TokenType::End, 0, ""});
    return tokens;
}

std::string TokenName(TokenType t){
    switch(t){
        case TokenType::Number: return "Number";
        case TokenType::Plus: return "Plus";
        case TokenType::Minus: return "Minus";
        case TokenType::Slash: return "Slash";
        case TokenType::Star: return "Star";
        case TokenType::Lparen: return "Lparen";
        case TokenType::Rparen: return "Rparen";
        case TokenType::Identifier: return "Identifier";
        case TokenType::End: return "EOF";
    }
    return "Unknown";
}

int main(){
    std::string src_input;
    std::cout << "Entrez une source: ";
    std::getline(std::cin, src_input);

    Lexer L1(src_input);
    std::vector<Token> tokens = L1.Tokenizer();

    std::cout << "Les tokens de la source sont: " << "\n\n";

    for(Token t : tokens){
        std::cout << TokenName(t.type);
        if(t.type == TokenType::Number) std::cout << "(" << t.value << ")";
        if(t.type == TokenType::Identifier) std::cout << "(" << t.text << ")";
        std::cout << "\n";
    }
}