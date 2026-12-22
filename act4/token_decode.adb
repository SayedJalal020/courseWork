--/*****************************************************************/
--/* NAME: [YOUR NAME HERE]                                        */
--/* ASGT: Activity 05                                             */
--/* ORGN: CSUB - CMPS 3500                                        */
--/* FILE: token_decode.adb                                        */
--/* DATE: [CHANGE THIS: MM/DD/YYYY]                               */
--/*****************************************************************/

with Ada.Text_IO;           use Ada.Text_IO;
with Ada.Integer_Text_IO;   use Ada.Integer_Text_IO;
with Ada.Strings.Unbounded; use Ada.Strings.Unbounded;

procedure Token_Decode is

   -- Matrix size used in this starter example.
   -- For your final solution, change this to 5.
   matrix_size : constant Integer := 6;

   -- Valid row and column indices for the matrix.
   subtype index_type is Integer range 1 .. matrix_size;

   -- Matrix type used to store the key matrix.
   type matrix_type is array (index_type, index_type) of Integer;

   -- Smaller matrix type used during determinant recursion.
   type small_matrix_type is
     array (Positive range <>, Positive range <>) of Integer;

   -- Record used to store the three token parts.
   type token_record is record
      header    : Unbounded_String;
      payload   : Unbounded_String;
      signature : Unbounded_String;
   end record;

   -- Matrix loaded from key_matrix.in.
   key_matrix : matrix_type;

   -- Read the token from token.txt.
   function Read_Token return String is
      token_file : File_Type;
      line       : String (1 .. 300);
      last       : Natural;
   begin
      Open (token_file, In_File, "token.txt");
      Get_Line (token_file, line, last);
      Close (token_file);
      return line (1 .. last);
   end Read_Token;

   -- Read the matrix from key_matrix.in.
   procedure Read_Matrix (m : out matrix_type) is
      matrix_file : File_Type;
   begin
      Open (matrix_file, In_File, "key_matrix.in");
      for row in index_type loop
         for col in index_type loop
            Get (matrix_file, m (row, col));
         end loop;
      end loop;
      Close (matrix_file);
   end Read_Matrix;

   -- Print the matrix in a readable format.
   procedure Print_Matrix (m : matrix_type) is
   begin
      for row in index_type loop
         for col in index_type loop
            Put (m (row, col), Width => 4);
         end loop;
         New_Line;
      end loop;
   end Print_Matrix;

   -- Compute the determinant recursively using cofactor expansion.
   function Determinant (m : small_matrix_type) return Integer is
      n     : constant Integer := m'Length (1);
      total : Integer := 0;
      sign  : Integer := 1;
   begin
      if n = 1 then
         return m (m'First (1), m'First (2));
      end if;

      if n = 2 then
         return
           m (m'First (1), m'First (2)) * m (m'First (1) + 1, m'First (2) + 1)
           - m (m'First (1), m'First (2) + 1)
             * m (m'First (1) + 1, m'First (2));
      end if;

      for excluded_col in 1 .. n loop
         declare
            minor     : small_matrix_type (1 .. n - 1, 1 .. n - 1);
            minor_row : Integer := 1;
            minor_col : Integer;
         begin
            for row in 2 .. n loop
               minor_col := 1;
               for col in 1 .. n loop
                  if col /= excluded_col then
                     minor (minor_row, minor_col) := m (row, col);
                     minor_col := minor_col + 1;
                  end if;
               end loop;
               minor_row := minor_row + 1;
            end loop;

            total := total + sign * m (1, excluded_col) * Determinant (minor);
            sign := -sign;
         end;
      end loop;

      return total;
   end Determinant;

   -- Split a token into header, payload, and signature.
   function Split_Token (s : String) return token_record is
      dot_one : Integer := 0;
      dot_two : Integer := 0;
      token   : token_record;
   begin
      for i in s'Range loop
         if s (i) = '.' then
            if dot_one = 0 then
               dot_one := i;
            elsif dot_two = 0 then
               dot_two := i;
            end if;
         end if;
      end loop;

      if dot_one = 0 or else dot_two = 0 then
         Put_Line ("STATUS: REJECTED");
         Put_Line ("REASON: INVALID TOKEN FORMAT");
         raise Program_Error;
      end if;

      token.header := To_Unbounded_String (s (s'First .. dot_one - 1));
      token.payload := To_Unbounded_String (s (dot_one + 1 .. dot_two - 1));
      token.signature := To_Unbounded_String (s (dot_two + 1 .. s'Last));
      return token;
   end Split_Token;

   -- Decode the payload using a backward shift that changes by position.
   -- Uppercase letters and digits are shifted. '_' becomes a blank space.
   function Decode_Payload (encoded_text : String; key : Integer) return String
   is
      decoded_text : String (1 .. encoded_text'Length);
      position     : Integer := 1;
      shift_amount : Integer;
      letter_value : Integer;
      digit_value  : Integer;
   begin
      for i in encoded_text'Range loop
         shift_amount := (key + position - 1) mod 26;

         if encoded_text (i) in 'A' .. 'Z' then
            letter_value :=
              Character'Pos (encoded_text (i)) - Character'Pos ('A');
            letter_value := (letter_value - shift_amount + 26) mod 26;
            decoded_text (position) :=
              Character'Val (Character'Pos ('A') + letter_value);

         elsif encoded_text (i) = '_' then
            decoded_text (position) := ' ';

         elsif encoded_text (i) in '0' .. '9' then
            digit_value :=
              Character'Pos (encoded_text (i)) - Character'Pos ('0');
            digit_value :=
              (digit_value - ((key + position - 1) mod 10) + 10) mod 10;
            decoded_text (position) :=
              Character'Val (Character'Pos ('0') + digit_value);

         else
            decoded_text (position) := encoded_text (i);
         end if;

         position := position + 1;
      end loop;

      return decoded_text;
   end Decode_Payload;

   -- Compute a simple checksum for the decoded payload.
   function Checksum (plain_text : String) return Integer is
      total : Integer := 0;
   begin
      for ch of plain_text loop
         total := (total * 31 + Character'Pos (ch)) mod 100000;
      end loop;
      return total;
   end Checksum;

   -- Convert the fixed-size matrix into the unconstrained matrix type.
   function To_Small_Matrix (m : matrix_type) return small_matrix_type is
      result : small_matrix_type (1 .. matrix_size, 1 .. matrix_size);
   begin
      for row in index_type loop
         for col in index_type loop
            result (row, col) := m (row, col);
         end loop;
      end loop;
      return result;
   end To_Small_Matrix;

   -- Main program variables.
   raw_token    : constant String := Read_Token;
   token_parts  : token_record;
   det_value    : Integer;
   derived_key  : Integer;
   decoded_text : Unbounded_String;
   actual_sig   : Integer;
   given_sig    : Integer;

begin
   Read_Matrix (key_matrix);

   Put_Line ("Input matrix (6x6)");
   Put_Line ("******************");
   Print_Matrix (key_matrix);
   New_Line;

   Put_Line ("Input token");
   Put_Line ("***********");
   Put_Line (raw_token);
   New_Line;

   token_parts := Split_Token (raw_token);

   det_value := Determinant (To_Small_Matrix (key_matrix));
   Put_Line ("det(key_matrix)");
   Put_Line (Integer'Image (det_value));
   New_Line;

   if det_value = 0 then
      Put_Line ("STATUS: REJECTED");
      Put_Line ("REASON: INVALID KEY MATRIX (SINGULAR)");
      return;
   end if;

   derived_key := abs (det_value) mod 26;
   Put_Line ("Derived key");
   Put_Line (Integer'Image (derived_key));
   New_Line;

   decoded_text :=
     To_Unbounded_String
       (Decode_Payload (To_String (token_parts.payload), derived_key));

   Put_Line ("Decoded payload");
   Put_Line ("***************");
   Put_Line (To_String (decoded_text));
   New_Line;

   actual_sig := Checksum (To_String (decoded_text));

   begin
      given_sig := Integer'Value (To_String (token_parts.signature));
   exception
      when others =>
         Put_Line ("STATUS: REJECTED");
         Put_Line ("REASON: INVALID SIGNATURE FORMAT");
         return;
   end;

   if actual_sig /= given_sig then
      Put_Line ("STATUS: REJECTED");
      Put_Line ("REASON: SIGNATURE MISMATCH");
      Put_Line ("Expected signature");
      Put_Line (Integer'Image (actual_sig));
      return;
   end if;

   Put_Line ("STATUS: ACCEPTED");
   Put_Line ("DELIVERY_CODE: " & Integer'Image (actual_sig));

end Token_Decode;
