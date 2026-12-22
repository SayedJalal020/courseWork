with Ada.Text_IO;         use Ada.Text_IO;
with Ada.Integer_Text_IO; use Ada.Integer_Text_IO;
with Ada.Command_Line;    use Ada.Command_Line;

procedure My_Token_Decode is

   type MATRIX is array(1..5, 1..5) of INTEGER;
   K : MATRIX;

   det : INTEGER := 0;
   key : INTEGER := 0;

   token_line : STRING(1..200);
   last       : NATURAL;

   header        : STRING(1..50);
   payload       : STRING(1..150);
   signature_str : STRING(1..20);

   payload_len : INTEGER := 0;
   sig         : INTEGER := 0;

   decoded : STRING(1..150);

   --------------------------------------------------
   function Determinant(M : MATRIX; N : INTEGER) return INTEGER is
      sub : MATRIX;
      sign : INTEGER := 1;
      result : INTEGER := 0;
   begin
      if N = 1 then
         return M(1,1);
      end if;

      for f in 1..N loop
         declare
            subi : INTEGER := 1;
         begin
            for i in 2..N loop
               declare
                  subj : INTEGER := 1;
               begin
                  for j in 1..N loop
                     if j /= f then
                        sub(subi, subj) := M(i,j);
                        subj := subj + 1;
                     end if;
                  end loop;
               end;
               subi := subi + 1;
            end loop;
         end;

         result := result + sign * M(1,f) * Determinant(sub, N-1);
         sign := -sign;
      end loop;

      return result;
   end Determinant;

   --------------------------------------------------
   function Decode(P : STRING; Len : INTEGER; Key : INTEGER) return STRING is
      result : STRING(1..Len);
      c : CHARACTER;
      val : INTEGER;
   begin
      for i in 1..Len loop
         c := P(i);

         if c = '_' then
            result(i) := ' ';
         elsif c >= 'A' and c <= 'Z' then
            val := Character'Pos(c) - Character'Pos('A');
            val := (val + Key) mod 26;  -- FIXED direction
            result(i) := Character'Val(val + Character'Pos('A'));
         else
            result(i) := c;
         end if;
      end loop;

      return result;
   end Decode;

   --------------------------------------------------
   function Checksum(S : STRING; Len : INTEGER) return INTEGER is
      total : INTEGER := 0;
   begin
      for i in 1..Len loop
         total := (total * 31 + Character'Pos(S(i))) mod 100000;
      end loop;
      return total;
   end Checksum;

   --------------------------------------------------
   procedure Split_Token(Line : STRING; L : INTEGER) is
      dot1, dot2 : INTEGER := 0;
      h_len, s_len : INTEGER;
   begin
      for i in 1..L loop
         if Line(i) = '.' then
            if dot1 = 0 then
               dot1 := i;
            else
               dot2 := i;
            end if;
         end if;
      end loop;

      -- HEADER
      h_len := dot1 - 1;
      header(1..h_len) := Line(1..h_len);

      -- PAYLOAD
      payload_len := dot2 - dot1 - 1;
      payload(1..payload_len) := Line(dot1+1 .. dot2-1);

      -- SIGNATURE
      s_len := L - dot2;
      signature_str(1..s_len) := Line(dot2+1 .. L);

      sig := 0;
      for i in 1..s_len loop
         if signature_str(i) >= '0' and signature_str(i) <= '9' then
            sig := sig * 10 +
              (Character'Pos(signature_str(i)) - Character'Pos('0'));
         end if;
      end loop;
   end Split_Token;

   matrix_file : FILE_TYPE;
   token_file  : FILE_TYPE;

begin

   if Argument_Count /= 2 then
      Put_Line("Usage: ./my_token_decode <matrix_file> <token_file>");
      return;
   end if;

   --------------------------------------------------
   -- READ + PRINT MATRIX
   --------------------------------------------------
   Open(matrix_file, In_File, Argument(1));

   for i in 1..5 loop
      for j in 1..5 loop
         Get(matrix_file, K(i,j));
      end loop;
   end loop;
   Close(matrix_file);

   Put_Line("Input matrix (5x5)");
   Put_Line("******************");
   for i in 1..5 loop
      for j in 1..5 loop
         Put(K(i,j), 4);
      end loop;
      New_Line;
   end loop;
   New_Line;

   --------------------------------------------------
   -- READ + PRINT TOKEN
   --------------------------------------------------
   Open(token_file, In_File, Argument(2));
   Get_Line(token_file, token_line, last);
   Close(token_file);

   Put_Line("Input token");
   Put_Line("***********");
   Put_Line(token_line(1..last));
   New_Line;

   --------------------------------------------------
   -- DET + KEY
   --------------------------------------------------
   det := Determinant(K, 5);

   Put_Line("det(key_matrix)");
   Put(det, 4);
   New_Line;
   New_Line;

   if det = 0 then
      Put_Line("STATUS: REJECTED");
      Put_Line("REASON: SINGULAR MATRIX");
      return;
   end if;

   if det < 0 then
      key := (-det) mod 26;
   else
      key := det mod 26;
   end if;

   Put_Line("Derived key");
   Put(key, 4);
   New_Line;
   New_Line;

   --------------------------------------------------
   -- SPLIT + DECODE
   --------------------------------------------------
   Split_Token(token_line, last);

   decoded(1..payload_len) := Decode(payload, payload_len, key);

   Put_Line("Decoded payload");
   Put_Line("***************");
   Put_Line(decoded(1..payload_len));
   New_Line;

   --------------------------------------------------
   -- CHECK
   --------------------------------------------------
   declare
      chk : INTEGER;
   begin
      chk := Checksum(decoded, payload_len);

      if chk = sig then
         Put_Line("STATUS: ACCEPTED");
         Put("DELIVERY_CODE: ");
         Put(sig, 6);
         New_Line;
      else
         Put_Line("STATUS: REJECTED");
         Put_Line("REASON: SIGNATURE MISMATCH");
      end if;
   end;

end My_Token_Decode;
