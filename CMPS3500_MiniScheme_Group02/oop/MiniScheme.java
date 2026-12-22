import java.util.*;

public class MiniScheme {

    // Simple token structure
    static class Token {
        String value;
        Token(String v) { value = v; }
    }

    // Tokenizer (very basic)
    static List<Token> tokenize(String input) {
        List<Token> tokens = new ArrayList<>();
        String[] parts = input.replace("(", " ( ")
                              .replace(")", " ) ")
                              .trim()
                              .split("\\s+");

        for (String part : parts) {
            tokens.add(new Token(part));
        }
        return tokens;
    }

    // Simple parser (just prints tokens for now)
    static void parse(List<Token> tokens) {
        System.out.println("Tokens:");
        for (Token t : tokens) {
            System.out.println("  " + t.value);
        }
    }

    public static void main(String[] args) throws Exception {
        if (args.length < 1) {
            System.out.println("Status: ERROR");
            System.out.println("Error: no input file provided");
            return;
        }

        String source = FileLoaderStub.readFile(args[0]);

        List<Token> tokens = tokenize(source);
        parse(tokens);

        System.out.println("Status: OK");
        System.out.println("Result: (Java implementation in progress)");
        System.out.println("Type: unknown");
    }
}
