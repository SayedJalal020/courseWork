
/*****************************************************************/
/* NAME: Your Name                                               */
/* ASGT: Activity 05                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: Test.java                                               */
/* DATE: MM/DD/YYYY                                              */
/*****************************************************************/

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.LinkedList;
import java.util.List;

/*
 * Test.java demonstrates a variety of basic Java constructs, including:
 *   - primitive vs. wrapper types
 *   - reading a single character from standard input
 *   - reading a full line of text from standard input
 *   - reading all lines from a file into a List
 *   - splitting and parsing strings
 *
 * Before running, make sure a file named file.in exists in the same directory.
 * Example contents of file.in:
 *   1 This is the first line in the file
 *   2 This is the second line
 *   3 This is the third line
 */
public class Test {
    public static void main(String[] args) throws IOException {
        // 'final' declares a constant -- size cannot be reassigned after this line.
        final int size = 30;

        // Integer is a wrapper class that boxes the primitive int into an Object.
        // Integer.valueOf(30) is preferred over 'new Integer(30)' (which is deprecated).
        Integer int_obj = Integer.valueOf(30);
        System.out.println("Integer object value: " + int_obj);
        System.out.println(int_obj);

        // Allocate a char array. Java initializes all elements to the null character '\0'.
        char[] array = new char[size];

        // System.in.read() returns the next byte as an int (0-255), not a char directly.
        // That is why a_char is declared as int, not char.
        System.out.println("Enter a single character:");
        int a_char = System.in.read();
        System.out.println("Char read: " + a_char + " SIZE: " + size);

        // args[] holds any command-line arguments passed when running: java Test arg1 arg2 ...
        // If none are provided, args.length is 0 and this loop body never executes.
        for (int i = 0; i < args.length; i++) {
            System.out.print(i == 0 ? args[i] : " " + args[i]);
        }
        System.out.println();

        // Wrap System.in in a BufferedReader so we can read full lines with readLine().
        // InputStreamReader bridges raw bytes (System.in) to a character stream.
        InputStreamReader input_stream_reader = new InputStreamReader(System.in);
        BufferedReader stdin = new BufferedReader(input_stream_reader);

        // After System.in.read() above, a newline '\n' remains in the input buffer.
        // The first readLine() call consumes that leftover newline so the next call
        // correctly reads the line the user actually types.
        System.out.println("What is your numerical ID?");
        String buffer = stdin.readLine(); // consumes the leftover newline from earlier
        String id = stdin.readLine();     // reads the user's actual input

        // Integer.parseInt() converts a String of digits to a primitive int.
        // It throws NumberFormatException if the string is not a valid integer.
        int int_id = Integer.parseInt(id);

        // A double literal like 5.4 is stored in IEEE 754 double-precision format.
        double num = 5.4;
        System.out.print(
                "Num: " + num + " A Literal is enclosed in quotes\n\n");

        System.out.println(int_id + " = " + id);

        // Open file.in for reading. The file must exist in the current working directory.
        // BufferedReader wraps FileReader to read efficiently in chunks (4096-byte buffer).
        FileReader file_reader = new FileReader("file.in");
        BufferedReader infile = new BufferedReader(file_reader, 4096);

        // LinkedList<String> stores all lines in the order they are read.
        // Declaring the variable as List<String> (the interface) keeps the code flexible --
        // we could swap LinkedList for ArrayList without changing any other line.
        List<String> lines = new LinkedList<String>();

        // Read the first line before the loop so we can use it as the loop condition.
        // readLine() returns null when the end of the file is reached.
        String line = infile.readLine();
        System.out.println("Line: " + line + "\n\n");

        while (line != null) {
            lines.add(line);
            line = infile.readLine();
        }

        // After reaching EOF, infile.read() returns -1.
        // This confirms the file was fully consumed.
        a_char = infile.read();
        System.out.print("EOF: " + a_char + "\n\n");

        for (int i = 0; i <= 2; i++) {
            System.out.print("lines[i]: " + lines.get(i) + "\n\n");
        }

        // trim() removes leading and trailing whitespace from the string.
        String tmp = lines.get(0);
        tmp = tmp.trim();

        // split("\\s+") splits on one or more whitespace characters (spaces, tabs, etc.).
        // The result is an array of tokens; split_line[0] is the first token on the line.
        String[] split_line = tmp.split("\\s+");

        // Parse the first token as an integer.
        int inum = Integer.parseInt(split_line[0]);
        System.out.print("first integer value: " + inum + "\n\n");

        // Always close file resources when done to release the file handle.
        infile.close();

        // array and buffer are declared but not otherwise used in this demo.
        // This check suppresses unused-variable warnings in some IDEs.
        if (array.length == 0 || buffer == null) {
            System.out.println();
        }
    }
}