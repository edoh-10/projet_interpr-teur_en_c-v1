#include <iostream>
#include <string>
#include <vector>

enum class TokenType{
    Number,
    Plus,
    Minus,
    Star,
    Slash,
    Lparen,
    Rparen,
    End
};

struct Token{
    TokenType type;
    int value;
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
    this->source = src;
    this->i = 0;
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
            tokens.push_back({TokenType::Number, value});
        }else if(c == '+'){
            tokens.push_back({TokenType::Plus, 0}); 
            advance();
        }else if(c == '-'){
            tokens.push_back({TokenType::Minus, 0});
            advance(); 
        }else if(c == '*'){
            tokens.push_back({TokenType::Star, 0});
            advance();
        }else if(c == '/'){
            tokens.push_back({TokenType::Slash, 0});
            advance();
        }else if(c == '('){
            tokens.push_back({TokenType::Lparen, 0});
            advance();
        }else if(c == ')'){
            tokens.push_back({TokenType::Rparen, 0});
            advance();
        }else{
            std::cout << "Caractère inconnu: (" << c << ")" << "\n";
            advance();
        }
    }

    tokens.push_back({TokenType::End, 0});
    return tokens;
}

std::string TokenName(TokenType t){
    switch(t){
        case TokenType::Number: return "Number";
        case TokenType::Plus: return "Plus";
        case TokenType::Minus: return "Minus";
        case TokenType::Star: return "Star";
        case TokenType::Slash: return "Slash";
        case TokenType::Lparen: return "Lparen";
        case TokenType::Rparen: return "Rparen";
        case TokenType::End: return "EOF";
    }
    return "Unknown";
}

int main(){
    std::string src_input;
    std::cout << "Entrez une source: ";
    std::getline(std::cin, src_input);

    Lexer L1(src_input);

    std::cout << "\n\n";
    std::cout << "Les tokens de la source sont: " << "\n\n";

    std::vector<Token> tokens = L1.Tokenizer();
    for(Token t : tokens){
        std::cout << TokenName(t.type);
        if(t.type == TokenType::Number) std::cout << "(" << t.value << ")";
        std::cout << "\n";
    }
}