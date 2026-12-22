/*************************************************
* File: procedural.cpp
* CMPS 3500 - Final Project
* Authors: Group 2
* Date: 03/29/2026
*************************************************/
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// Reads the inputted file.
string readFile(const string& file_path)
{
    ifstream input_stream(file_path);
    ostringstream string_buffer;
    string_buffer << input_stream.rdbuf();
    return string_buffer.str();
}


// Tokens are stored in two parallel arrays that share
// the same index. token_type[i] holds the category of
// token i and token_text[i] holds the raw text.
// Token types:
//   0 = left parenthesis '('
//   1 = right parenthesis ')'
//   2 = integer  (42, -3)
//   3 = boolean  (#t or #f)
//   4 = identifier (variable names, operators, keywords)
vector<int> token_type;
vector<string> token_text;

// Returns the total number of tokens stored so far.
int getTokenCount()
{
    return (int)token_type.size();
}

// Appends a new token with the given type and text
// to the parallel arrays. Returns the index of the
// newly added token.
int addToken(int type, const string& text)
{
    token_type.push_back(type);
    token_text.push_back(text);
    return (int)token_type.size() - 1;
}

// Catergorizes the characters into symbols and stores the result as a token in
// the parallel arrays.
void tokenize(const string& source_code)
{
    // clear any tokens from a previous run
    token_type.clear();
    token_text.clear();

    int position = 0;
    int source_length = (int)source_code.size();

    // walk through every character in the source code
    while (position < source_length)
    {
        // skip spaces
        if (isspace(source_code[position]))
        {
            position++;
            continue;
        }

        // left parenthesis — store as token type 0
        if (source_code[position] == '(')
        {
            addToken(0, "(");
            position++;
        }
        // right parenthesis — store as token type 1
        else if (source_code[position] == ')')
        {
            addToken(1, ")");
            position++;
        }
        // '#' character: check if this is a boolean, 
        // If the next character is 't' or 'f'
        // store it as a boolean token (#t or #f).
        // elsee treat as an identifier.
        else if (source_code[position] == '#')
        {
            if (position + 1 < source_length && (source_code[position + 1] == 't'
                || source_code[position + 1] == 'f'))
            {
                string boolean_value(1, source_code[position]);
                boolean_value += source_code[position + 1];
                addToken(3, boolean_value);
                position += 2;
            }
            else
            {
                // unknown '#' sequence: collect all characters until whitespace or a
                // parenthesis and store as identifier
                string unknown_sequence(1, source_code[position]);
                position++;
                while (position < source_length && !isspace(source_code[position])
                       && source_code[position] != '('
                       && source_code[position] != ')')
                {
                    unknown_sequence += source_code[position];
                    position++;
                }
                addToken(4, unknown_sequence);
            }
        }
        // digit character: collect all consecutive digits to form an integer 
        else if (isdigit(source_code[position]))
        {
            string number_text;
            while (position < source_length && isdigit(source_code[position]))
            {
                number_text += source_code[position];
                position++;
            }
            addToken(2, number_text);
        }
        // '-' followed by a digit: 
        // If the previous token was '(' or no previous token,
        // treat as a negative number. Else as a minus.
        else if (source_code[position] == '-' && position + 1 < source_length
                 && isdigit(source_code[position + 1]))
        {
            bool treat_as_negative = true;
            if (treat_as_negative)
            {
                // collect the '-' and following digits
                // as a single negative integer token
                string number_text("-");
                position++;
                while (position < source_length && isdigit(source_code[position]))
                {
                    number_text += source_code[position];
                    position++;
                }
                addToken(2, number_text);
            }
            else
            {
                // treat '-' as the minus operator: collect it as an identifier
                string symbol_text;
                while (position < source_length && !isspace(source_code[position])
                       && source_code[position] != '('
                       && source_code[position] != ')')
                {
                    symbol_text += source_code[position];
                    position++;
                }
                addToken(4, symbol_text);
            }
        }
        // anything else: collect characters until whitespace or a parenthesis \
        // to form an identifier token.
        else
        {
            string symbol_text;
            while (position < source_length && !isspace(source_code[position])
                   && source_code[position] != '(' 
                   && source_code[position] != ')')
            {
                symbol_text += source_code[position];
                position++;
            }
            addToken(4, symbol_text);
        }
    }
}


// AST nodes are stored in five parallel arrays that
// share the same index. 
//   type 0 (int)  — node_integer holds the value
//   type 1 (bool) — node_boolean holds true/false
//   type 2 (id)   — node_name holds the identifier
//   type 3 (List) — node_children holds indices of
//                    child nodes in these same arrays
vector<int> node_type;
vector<int> node_integer;
vector<bool> node_boolean;
vector<string> node_name;
vector<vector<int>> node_children;

// Returns the total number of AST nodes stored.
int getNodeCount()
{
    return (int)node_type.size();
}

// Creates a new int node with the given numbe value. 
// Returns the index of the new node.
int addIntegerNode(int value)
{
    node_type.push_back(0);
    node_integer.push_back(value);
    node_boolean.push_back(false);
    node_name.push_back("");
    node_children.push_back({});
    return getNodeCount() - 1;
}

// Creates a new bool node with the given true/false value. 
// Returns the index of the new node.
int addBooleanNode(bool value)
{
    node_type.push_back(1);
    node_integer.push_back(0);
    node_boolean.push_back(value);
    node_name.push_back("");
    node_children.push_back({});
    return getNodeCount() - 1;
}

// Creates a new id node with the given name string.
int addIdentifierNode(
    const string& identifier_name)
{
    node_type.push_back(2);
    node_integer.push_back(0);
    node_boolean.push_back(false);
    node_name.push_back(identifier_name);
    node_children.push_back({});
    return getNodeCount() - 1;
}

// Creates a new List node where it children are the nodes at the indices.
// Returns the index of the new node.
int addListNode(const vector<int>& child_indices)
{
    node_type.push_back(3);
    node_integer.push_back(0);
    node_boolean.push_back(false);
    node_name.push_back("");
    node_children.push_back(child_indices);
    return getNodeCount() - 1;
}

// Removes all AST nodes from storage. Called before parsing.
void clearAllNodes()
{
    node_type.clear();
    node_integer.clear();
    node_boolean.clear();
    node_name.clear();
    node_children.clear();
}


// Parses one expression starting at current_positio in the token list. 
// On success, returns true and sets output_node to the AST node index for the
// parsed expression and output_next_position to the
// token position right after the parsed expression.
// On failure returns false.
bool parseExpression(int current_position,int& output_node,int& output_next_position)
{
    // went past the end of the token list
    if (current_position >= getTokenCount())
        return false;

    int current_token_type = token_type[current_position];

    // integer  — create an int leaf node and go past this single token
    if (current_token_type == 2)
    {
        output_node = addIntegerNode(atoi(token_text[current_position].c_str()));
        output_next_position = current_position + 1;
        return true;
    }

    // boolean  — create a bool leaf node and go past this single token
    if (current_token_type == 3)
    {
        output_node = addBooleanNode(token_text[current_position] == "#t");
        output_next_position = current_position + 1;
        return true;
    }

    // identifier — create an id leaf node and go past this single token
    if (current_token_type == 4)
    {
        output_node = addIdentifierNode(token_text[current_position]);
        output_next_position = current_position + 1;
        return true;
    }

    // left parenthesis — collect all child node into a List node.
    if (current_token_type == 0)
    {
        current_position++; // skip '('
        vector<int> child_indices;

        // keep parsing until we hit ')' or run out of tokens
        while (current_position < getTokenCount()
        && token_type[current_position] != 1)
        {
            int child_node_index;
            int next_token_position;
            if (!parseExpression(current_position,child_node_index,
                next_token_position))
            {
                return false;
            }
            child_indices.push_back(child_node_index);
            current_position = next_token_position;
        }

        // if ran out of tokens without finding ')' 
        // then the parentheses are mismatched
        if (current_position >= getTokenCount())
            return false;

        current_position++; // skip ')'

        // create a List node containing all the children just parsed
        output_node = addListNode(child_indices);
        output_next_position = current_position;
        return true;
    }

    // if arrive here the current token is an unexpected ')' or something else
    return false;
}

// Parses every top-level expression in the token stream.
// Calls parseExpression() until all tokens are gone.
bool parseAllExpressions(
    vector<int>& top_level_expressions)
{
    top_level_expressions.clear();
    int current_position = 0;

    // keep parsing until all tokens are consumed
    while (current_position < getTokenCount())
    {
        int result_node, next_position;
        if (!parseExpression(current_position,result_node,next_position))
            return false;
        top_level_expressions.push_back(result_node);
        current_position = next_position;
    }
    return true;
}


// Print a single AST node and all of its children. 
// Each level of nesting adds two spaces of indentation 
// so tree structure is understandable.
void printAstNode(int node_index, int indentation_depth)
{
    // Build an indentation string with two spaces
    string indent_string(indentation_depth * 2, ' ');
    int current_node_type = node_type[node_index];

    // int node — print the integer value
    if (current_node_type == 0)
    {
        cout << indent_string << "int(" << node_integer[node_index] << ")" << endl;
    }
    // bool node — print #t for true or #f for false
    else if (current_node_type == 1)
    {
        cout << indent_string << "bool(" << (node_boolean[node_index] ? "#t" : "#f")
             << ")" << endl;
    }
    // id node — print the identifier name
    else if (current_node_type == 2)
    {
        cout << indent_string << "id(" << node_name[node_index] << ")" << endl;
    }
    // List node — print "List" then print each child
    else if (current_node_type == 3)
    {
        cout << indent_string << "List" << endl;
        for (int child = 0; child < (int)node_children[node_index].size(); child++)
        {
            printAstNode(node_children[node_index][child], indentation_depth + 1);
        }
    }
}


vector<int> frame_parent;

// Appends a new environment frame with the given parent frame. 
// Returns the index of the new frame.
int addFrame(int parent)
{
    frame_parent.push_back(parent);
    return (int)frame_parent.size() - 1;
}

// Bindings are stored in six parallel arrays. Each entry maps a variable name 
// to a typed value inside a specific frame.
// binding_val_type: 0=int, 1=bool, 2=closure
vector<int> binding_frame;
vector<string> binding_var_name;
vector<int> binding_val_type;
vector<int> binding_int_val;
vector<bool> binding_bool_val;
vector<int> binding_closure_id;

// Appends a new variable binding to the parallel arrays, 
// associating the variable name with a typed value in the specified frame.
void addBinding(int frame, const string& name, int val_type, int int_val, 
                bool bool_val, int closure_id)
{
    binding_frame.push_back(frame);
    binding_var_name.push_back(name);
    binding_val_type.push_back(val_type);
    binding_int_val.push_back(int_val);
    binding_bool_val.push_back(bool_val);
    binding_closure_id.push_back(closure_id);
}

// Closures are stored in three parallel arrays.
vector<vector<string>> closure_param_names;
vector<int> closure_body_node;
vector<int> closure_env_frame;

// Appends a new closure to the parallel arrays
// Returns the index of the new closure.
int addClosure(const vector<string>& parameter_names, int body_node, int env_frame)
{
    closure_param_names.push_back(parameter_names);
    closure_body_node.push_back(body_node);
    closure_env_frame.push_back(env_frame);
    return (int)closure_param_names.size() - 1;
}

// Searches for a variable by name 
// Returns true if the variable is found and fills the output parameters with the
// stored value.
bool lookupVariable(const string& name, int frame, int& out_type, int& out_integer, 
                    bool& out_boolean, int& out_closure_id) 
{
    int current_frame = frame;
    while (current_frame != -1)
    {
        // search last-to-first
        for (int i = (int)binding_frame.size() - 1; i >= 0; i--)
        {
            if (binding_frame[i] == current_frame && binding_var_name[i] == name)
            {
                out_type = binding_val_type[i];
                out_integer = binding_int_val[i];
                out_boolean = binding_bool_val[i];
                out_closure_id = binding_closure_id[i];
                return true;
            }
        }
        current_frame = frame_parent[current_frame];
    }
    return false;
}

// Resets all evaluator parallel arrays
void clearEvaluator()
{
    frame_parent.clear();
    binding_frame.clear();
    binding_var_name.clear();
    binding_val_type.clear();
    binding_int_val.clear();
    binding_bool_val.clear();
    binding_closure_id.clear();
    closure_param_names.clear();
    closure_body_node.clear();
    closure_env_frame.clear();
}


// Evaluates an AST node in the given environment frame. 
// Success returns true and fills out_type
// (0=int, 1=bool, 2=closure)
bool evaluate(int node_index, int frame, int& out_type, int& out_integer,
              bool& out_boolean, int& out_closure_id, string& out_error)
{
    int current_node_type = node_type[node_index];

    // Integer literals evaluate to themselves.
    // Return the stored integer value directly.
    if (current_node_type == 0)
    {
        out_type = 0;
        out_integer = node_integer[node_index];
        return true;
    }

    // Boolean literals evaluate to themselves.
    // Return the stored boolean value directly.
    if (current_node_type == 1)
    {
        out_type = 1;
        out_boolean = node_boolean[node_index];
        return true;
    }

    // Identifiers are variable references. 
    // Look up the name in the current environment 
    // If not found, throw UNDECLARED_IDENTIFIER error.
    if (current_node_type == 2)
    {
        if (!lookupVariable(node_name[node_index], frame, out_type, out_integer,
                            out_boolean, out_closure_id))  
        {
            out_error = "UNDECLARED_IDENTIFIER";
            return false;
        }
        return true;
    }

    // List nodes represent either special forms (define, let, lambda, if, cond) 
    // or function applications. 
    // Extract the first child as the head and check if it is an identifier to
    // determine which form to handle.
    vector<int>& children = node_children[node_index];
    if (children.empty())
    {
        out_error = "PARSE_ERROR";
        return false;
    }

    int head_node = children[0];
    string head_name;
    bool head_is_identifier = (node_type[head_node] == 2);
    
    if (head_is_identifier)
        head_name = node_name[head_node];

    // Evaluate the value expression, then bind the variable name to that value
    if (head_is_identifier && head_name == "define")
    {
        int value_type, value_integer, value_closure;
        bool value_boolean;
        
        if (!evaluate(children[2], frame, value_type, value_integer, value_boolean, 
                      value_closure, out_error))
        {
            return false;
        }

        string variable_name = node_name[children[1]]; 
        addBinding(frame, variable_name, value_type, value_integer, value_boolean, 
                    value_closure);

        out_type = value_type;
        out_integer = value_integer;
        out_boolean = value_boolean;
        out_closure_id = value_closure;
        return true;
    }

    // Create a new child frame, evaluate each binding value in the outer frame
    // add each variable to the new frame, then evaluate the body in the new frame.
    if (head_is_identifier && head_name == "let")
    {
        int new_frame = addFrame(frame);
        vector<int>& binding_list = node_children[children[1]];
        
        for (int i = 0; i < (int)binding_list.size(); i++)
        {
            vector<int>& binding_pair = node_children[binding_list[i]];
            string variable_name = node_name[binding_pair[0]];
            int value_type, value_integer, value_closure;
            bool value_boolean;
            
            // evaluate in outer frame
            if (!evaluate(binding_pair[1], frame, value_type, value_integer,
                          value_boolean, value_closure, out_error))
            {
                return false;
            }
            addBinding(new_frame, variable_name, value_type, value_integer,
                       value_boolean, value_closure);
        }
        // evaluate body in the new frame
        return evaluate(children[2], new_frame, out_type, out_integer, out_boolean,
                        out_closure_id, out_error);
    }

    // Collect the parameter names from the parameter list node,
    // the body is not evaluated now, runs when the closure is called. 
    if (head_is_identifier && head_name == "lambda")
    {
        vector<string> parameter_names;
        vector<int>& parameter_nodes = node_children[children[1]];
        
        for (int i = 0; i < (int)parameter_nodes.size(); i++)
        {
            parameter_names.push_back(node_name[parameter_nodes[i]]);
        }
        
        int closure_id = addClosure(parameter_names, children[2], frame);
        out_type = 2;
        out_closure_id = closure_id;
        return true;
    }

    // evaluate the test, confirm it is a boolean, then evaluate either the then or
    // else branch based on the test result.
    if (head_is_identifier && head_name == "if")
    {
        if ((int)children.size() != 4)
        {
            out_error = "PARSE_ERROR";
            return false;
        }
        int test_type, test_integer, test_closure;
        bool test_boolean;
        if (!evaluate(children[1], frame, test_type, test_integer, test_boolean, 
                      test_closure, out_error))
        {
            return false;
        }
        if (test_type != 1)
        {
            out_error = "TYPE_MISMATCH";
            return false;
        }
        if (test_boolean)
        {
            return evaluate(children[2], frame, out_type, out_integer, out_boolean, 
                            out_closure_id, out_error);
        }
        return evaluate(children[3], frame, out_type, out_integer, out_boolean, 
                        out_closure_id, out_error);
    }

    // if the condition is the keyword "else", evaluate its expression
    // and return. Otherwise evaluate the test, confirm it is boolean if true 
    // evaluate and return the clause expression, if no clause matches, 
    // TYPE_MISMATCH error.
    if (head_is_identifier && head_name == "cond")
    {
        for (int i = 1;
             i < (int)children.size(); i++)
        {
            vector<int>& clause_children = node_children[children[i]];
            int condition_node = clause_children[0];
            // else clause
            if (node_type[condition_node] == 2 
                && node_name[condition_node] == "else")
            {
                return evaluate(clause_children[1], frame, out_type, out_integer,
                                out_boolean, out_closure_id, out_error);
            }
            int test_type, test_integer, test_closure;
            bool test_boolean;
            if (!evaluate(condition_node, frame, test_type, test_integer, 
                          test_boolean, test_closure, out_error))
            {
                return false;
            }
            if (test_type != 1)
            {
                out_error = "TYPE_MISMATCH";
                return false;
            }
            if (test_boolean)
            {
                return evaluate(clause_children[1], frame, out_type, out_integer,
                    out_boolean, out_closure_id, out_error);
            }
        }
        out_error = "TYPE_MISMATCH";
        return false;
    }

    // Evaluate both operands, verify they are integers, then compute the result. 
    // Arithmetic operators return an integer, comparison operators return a boolean. 
    // Division by zero is caught and reported
    if (head_is_identifier && (head_name == "+" || head_name == "-"
         || head_name == "*" || head_name == "/"
         || head_name == "<" || head_name == ">"
         || head_name == "="))
    {
        int left_type, left_integer, left_closure;
        bool left_boolean;
        int right_type, right_integer, right_closure;
        bool right_boolean;
        if (!evaluate(children[1], frame, left_type, left_integer, left_boolean, 
                      left_closure, out_error))
        {
            return false;
        }
        if (!evaluate(children[2], frame, right_type, right_integer, right_boolean, 
                      right_closure, out_error))
        {
            return false;
        }
        if (left_type != 0 || right_type != 0)
        {
            out_error = "TYPE_MISMATCH";
            return false;
        }
        if (head_name == "+")
        {
            out_type = 0;
            out_integer = left_integer + right_integer;
            return true;
        }
        if (head_name == "-")
        {
            out_type = 0;
            out_integer = left_integer - right_integer;
            return true;
        }
        if (head_name == "*")
        {
            out_type = 0;
            out_integer = left_integer * right_integer;
            return true;
        }
        if (head_name == "/")
        {
            if (right_integer == 0)
            {
                out_error = "DIVISION_BY_ZERO";
                return false;
            }
            out_type = 0;
            out_integer = left_integer / right_integer;
            return true;
        }
        if (head_name == "<")
        {
            out_type = 1;
            out_boolean = (left_integer < right_integer);
            return true;
        }
        if (head_name == ">")
        {
            out_type = 1;
            out_boolean = (left_integer > right_integer);
            return true;
        }
        // "="
        out_type = 1;
        out_boolean = (left_integer == right_integer);
        return true;
    }

    
    // evaluate to obtain a closure. 
    // evaluate each argument, verify the argument count matches the closure 
    // parameter count, create a new frame parented to the closure's captured
    // environment, bind each parameter to its argument, 
    // and evaluate the closure body in that new frame.
    int function_type, function_integer, function_closure_id;
    bool function_boolean;
    if (!evaluate(head_node, frame, function_type, function_integer,function_boolean,
                  function_closure_id, out_error))
    {
        return false;
    }
    if (function_type != 2)
    {
        out_error = "TYPE_MISMATCH";
        return false;
    }

    // evaluate arguments
    int argument_count = (int)children.size() - 1;
    vector<int> argument_types(argument_count);
    vector<int> argument_integers(argument_count);
    vector<bool> argument_booleans(argument_count);
    vector<int> argument_closure_ids(argument_count);
    for (int i = 0; i < argument_count; i++)
    {
        int arg_type, arg_integer, arg_closure;
        bool arg_boolean;
        if (!evaluate(children[i + 1], frame, arg_type, arg_integer, arg_boolean, 
                      arg_closure, out_error))
        {
            return false;
        }
        argument_types[i] = arg_type;
        argument_integers[i] = arg_integer;
        argument_booleans[i] = arg_boolean;
        argument_closure_ids[i] = arg_closure;
    }

    // check arity
    int parameter_count = (int)closure_param_names[function_closure_id].size();
    if (argument_count != parameter_count)
    {
        out_error = "WRONG_ARITY";
        return false;
    }

    // create call frame parented to closure env
    int call_frame = addFrame(closure_env_frame[function_closure_id]);
    for (int i = 0; i < parameter_count; i++)
    {
        addBinding(call_frame, closure_param_names[function_closure_id][i],
                   argument_types[i], argument_integers[i], argument_booleans[i],
                   argument_closure_ids[i]);
    }

    // evaluate closure body in the call frame
    return evaluate(closure_body_node[function_closure_id], call_frame,
                    out_type, out_integer, out_boolean, out_closure_id, out_error);
}


int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        cout << "Status: ERROR" << endl;
        cout << "Error: no input file provided" << endl;
        return 1;
    }

    string input_filename = argv[1];
    string source_code = readFile(input_filename);

    if (source_code.empty())
    {
        cout << "Status: ERROR" << endl;
        cout << "Error: cannot open or empty file: " << input_filename << endl;
        return 1;
    }

    // Break the source code into tokens
    tokenize(source_code);

    // Build an AST from the token stream. Each top-level expression becomes a 
    // root node index stored in the output vector.
    clearAllNodes();
    vector<int> top_level_expressions;

    if (!parseAllExpressions(top_level_expressions))
    {
        cout << "Status: ERROR" << endl;
        cout << "Error: PARSE_ERROR" << endl;
        return 0;
    }

    // Evaluate every top-level expression in order. 
    // Definitions accumulate in this frame so later expressions can reference them. 
    // The result of the last expression is kept as the final output.
    clearEvaluator();
    int global_frame = addFrame(-1);

    int result_type = 0;
    int result_integer = 0;
    bool result_boolean = false;
    int result_closure_id = 0;
    string evaluation_error;

    for (int i = 0; i < (int)top_level_expressions.size(); i++)
    {
        if (!evaluate(top_level_expressions[i], global_frame, result_type,
                      result_integer, result_boolean, result_closure_id,
                      evaluation_error))
        {
            cout << "Status: ERROR" << endl;
            cout << "Error: " << evaluation_error << endl;
            return 0;
        }
    }

    // Print the result of the last evaluated expression
    cout << "Status: OK" << endl;
    if (result_type == 0)
    {
        cout << "Result: " << result_integer << endl;
        cout << "Type: int" << endl;
    }
    else if (result_type == 1)
    {
        cout << "Result: " << (result_boolean ? "#t" : "#f") << endl;
        cout << "Type: bool" << endl;
    }
    else if (result_type == 2)
    {
        cout << "Result: <closure>" << endl;
        cout << "Type: closure" << endl;
    }

    return 0;
}