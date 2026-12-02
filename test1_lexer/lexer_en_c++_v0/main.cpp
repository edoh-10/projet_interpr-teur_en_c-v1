#include <iostream>
#include <string>
#include <vector>

enum class TokenType{
    Number,
    Plus,
    Minus,
    Star,
    Slash,
    End
};

struct Token{
    TokenType Type;
    int value;
};

class Lexer{
    private:
        std::string source;
        int i;

        char peek();
        char advance();
    
    public:
        Lexer(std::string src);
        std::vector<Token> Tokenize();
};

char Lexer::peek(){
    if(i >= source.size()) return '\0';
    return source[i];
}

char Lexer::advance(){
    char c = peek();
    i++;
    return c;
}

Lexer::Lexer(std::string src){
    this->source = src;
    i = 0;
}

std::vector<Token> Lexer::Tokenize(){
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
        }else{
            std::cout << "Caractère inconnu" << "\n";
            advance();
        }

    }
    tokens.push_back({TokenType::End, 0});
    return tokens;
}

int main(){
    Lexer lexer("12 + 3 * 45");
    std::vector<Token> tokens = lexer.Tokenize();

    for(Token t : tokens){
        std::cout << (int)t.Type << " " << t.value << "\n";
    }
}