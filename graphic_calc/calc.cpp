#include <iostream>
#include <string>
#include <cctype>
#include <stdexcept>
#include <cmath>
#include <vector>



class Parser {
    //c++ types: int, double, std::string ,std::string_view (if #include <string_view> -> c++17+)
    std::string expr;
    std::string result = "";

    public:
        //constructor if using const vars you need to init before use in body
        //Parser(const std::string& e) : expr(e) {}
        Parser(const std::string& e) : expr(e) {
            remove_allspaces();
        }

        std::string solve(){
            if(validate_braces()) return solve(expr);
            throw std::runtime_error("invalid braces");
        }


    private:
        std::string solve(std::string to_solve){
            while(true){ 
                std::pair<int, int> pos = find_braces_pair(to_solve);
                if (pos.first > -1){
                    std::string substring = to_solve.substr(pos.first+1, pos.second-pos.first-1);
                    std::string result = solve(substring);
                    to_solve = to_solve.replace(pos.first,pos.second-pos.first+1, result);
                } 
                else break;
            }
            while(true){
                std::pair<int,std::vector<std::string>> op_pos = find_un_op(to_solve);
                if (op_pos.first > -1){
                    std::string result = std::to_string(solve_op(op_pos.second[0], "0", op_pos.second[1]));
                    to_solve = to_solve.replace(op_pos.first, op_pos.second[0].length()+op_pos.second[1].length(),result);
                    
                }
                else break;
            }

            while(true){
                std::pair<int,std::vector<std::string>> op_pos = find_bin_op(to_solve);
                if (op_pos.first > -1){
                    std::string result = std::to_string(solve_op(op_pos.second[0], op_pos.second[1], op_pos.second[2]));
                    to_solve = to_solve.replace(op_pos.first, op_pos.second[0].length()+op_pos.second[1].length()+op_pos.second[2].length(), result);
                    
                }
                else break;
            }
            
            return to_solve;
        } 

        std::pair<int, std::vector<std::string>> find_bin_op(const std::string& expr) {
            std::vector<std::string> un_ops = {"^","*", "/", "%", "mod","+", "-", "and", "or", "xor"};
            for (const auto& op : un_ops) {
                size_t pos = expr.find(op);
                if (pos != std::string::npos) {
                    int index = static_cast<int>(pos);    
                    std::string sub_left = expr.substr(0, index);
                    std::string value_left = get_value_until_before_op(sub_left);
                    int end = index+op.length();
                    std::string sub_right = expr.substr(end, expr.length());
                    std::string value_right = get_value_until_next_op(sub_right);
                    return {static_cast<int>(index-value_left.length()), {op, value_left, value_right}};
                }
            }
            return {-1, {"","",expr}};
        }
            

        std::pair<int, std::vector<std::string>> find_un_op(const std::string& expr) {
            std::vector<std::string> un_ops = {"sin", "cos", "tan", "abs", "sqrt", "log", "exp"};
            for (const auto& op : un_ops) {
                size_t pos = expr.find(op);
                if (pos != std::string::npos) {
                    int index = static_cast<int>(pos);
                    int end = index+op.length();
                    std::string sub = expr.substr(end, expr.length());
                    std::string value = get_value_until_next_op(sub);
                    return {index, {op, value}};
                }
            }
            return {-1, {"",expr}};
        }

        std::string get_value_until_before_op(const std::string& sub){
            std::vector<std::string> ops = {"sin", "cos", "tan", "abs", "sqrt", "log", "exp","+", "-", "*", "/", "^", "%", "mod","and", "or", "xor"};
            std::string result = sub;
            for (const auto& op : ops) {
                size_t pos = result.find(op);
                if (pos != std::string::npos) {
                    result = result.substr(pos+op.length(), result.length());
                    return get_value_until_next_op(result);
                }
            }
            return result;
        }


        std::string get_value_until_next_op(const std::string& sub){
            std::vector<std::string> ops = {"sin", "cos", "tan", "abs", "sqrt", "log", "exp","+", "-", "*", "/", "^", "%", "mod","and", "or", "xor"};
            std::string result = sub;
            for (const auto& op : ops) {
                size_t pos = result.find(op);
                if (pos != std::string::npos) {
                    result = result.substr(0, pos);
                    return get_value_until_next_op(result);
                }
            }
            return result;
        }
        
        std::pair<int, int> find_braces_pair(const std::string& expr) {
            int left_brace_P = -1;
            int right_brace_P = -1;
            int depth = 0;
            for (int i = 0; i < expr.length(); i++) {
                if (expr[i] == '(') {
                    depth++;
                    if (left_brace_P == -1) left_brace_P = i;
                } 
                else if (expr[i] == ')') {
                    depth--;
                    if (depth == 0) {
                        right_brace_P = i;
                        break;
                    }
                }
            }
            return {left_brace_P, right_brace_P};
        }


        void remove_allspaces() {
            std::string temp;
            for (char c : expr) {
                if (!std::isspace(c)) {
                    temp += c;
                }
            }
            result = temp;
        }

        //can't use switch for std::string apparently
        double solve_op(const std::string& op, const std::string& s_left, const std::string& s_right) {
            double left = std::stod(s_left);
            double right = std::stod(s_right);
            if (op == "+") return left + right;
            if (op == "-") return left - right;
            if (op == "*") return left * right;
            if (op == "/") {
                if (right == 0) throw std::runtime_error("Division by zero");
                return left / right;
            }
            if (op == "^") return std::pow(left, right);
            if (op == "%") return std::fmod(left, right);

            if (op == "sin") return std::sin(right);
            if (op == "cos") return std::cos(right);
            if (op == "tan") return std::tan(right);
            if (op == "sqrt") {
                if (right < 0) throw std::runtime_error("Square root of negative number");
                return std::sqrt(right);
            }
            if (op == "abs") return std::abs(right);
            throw std::runtime_error("Unknown operator: " + op);
        }

        bool validate_braces() const {
            int balance = 0;
            for (char c : expr) {
                if (c == '(') {
                    balance++;
                } else if (c == ')') {
                    balance--;
                    if (balance < 0) { // Closing parenthesis without opening
                        return false;
                    }
                }
            }
            return balance == 0;
        }
};

/*int main() {
    std::cout << "Calculator \n";
    std::cout << "Type expression or 'exit'\n\n";

    std::string expr;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, expr)) break;
        if (expr == "exit" || expr == "quit") break;
        if (expr.empty()) continue;

        try {
            Parser parser(expr);
            std::cout << parser.solve() << "\n";
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}*/

std::string evaluate_expression(const std::string& expr)
{
    try {
        Parser parser(expr);
        return parser.solve();   // must return std::string
    }
    catch (const std::exception& e) {
        return std::string("Error: ") + e.what();
    }
    catch (...) {
        return "Error";
    }
}
