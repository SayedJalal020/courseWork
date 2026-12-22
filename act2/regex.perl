#!/usr/bin/env perl
# =============================================================================
# CMPS 3500
# regex.perl (NYSE demo)
#
# Description:
#   Reads a NYSE (New York Stock Exchange) formatted input file, applies a
#   series of regular expression transformations to clean and reformat each
#   line, and writes the results to an output file. Lines whose first field
#   contains a number in the range 71–75 are also printed to the console.
#
# HOW TO USE:
#   1. Ensure Perl is installed on your system (perl --version).
#   2. Place the input file "nyse.in" in the same directory as this script.
#   3. Run the script from the command line:
#
#         perl regex.perl
#
#   4. The cleaned/reformatted output will be written to "nyse.out" in the
#      same directory.
#   5. Any line whose content matches a number in the range 71–75 will also
#      be printed to the terminal (stdout) showing field1 and field2.
#
# Input format (nyse.in):
#   Each line is expected to have three space-separated fields:
#     <number> <3-letter ticker> <company name>
#   Example:
#     12345 ABC AcmeCorp&Inc,ExtraInfo
#
# Output format (nyse.out):
#   Fields are reordered, company name is quoted, and various characters
#   are cleaned up.
#   Example:
#     ABC 12345 "Acme Corp and Inc"
# =============================================================================

use strict;    # Enforce strict variable declarations to catch typos/bugs
use warnings;  # Enable runtime warnings for common mistakes

# ---------------------------------------------------------------------------
# File setup
# ---------------------------------------------------------------------------

my $infile  = "nyse.in";   # Name of the input file to read from
my $outfile = "nyse.out";  # Name of the output file to write results to
my $output_lines = "";     # Scalar to accumulate transformed lines for final output

# Open the input file for reading ('<'); die with an error message if it fails
open(my $INFILE,  '<', $infile)  or die "Cannot open $infile: $!\n";

# Open the output file for writing ('>'); die with an error message if it fails
open(my $OUTFILE, '>', $outfile) or die "Cannot open $outfile: $!\n";

# ---------------------------------------------------------------------------
# Process each line of the input file
# ---------------------------------------------------------------------------

while (my $line = <$INFILE>) {

  # Remove the trailing newline character from the line
  chomp $line;

  # --- Normalization ---

  # Collapse multiple consecutive spaces into a single space
  # Pattern:  ' +'  matches one or more spaces
  # Replace:  ' '   a single space
  $line =~ s/ +/ /g;

  # --- Field reordering and quoting ---

  # Reorder fields: swap the numeric field (field 1) and the ticker (field 2),
  # then wrap the remainder (company name) in double quotes.
  # Capture groups:
  #   $1 = leading digits (e.g. "12345")
  #   $2 = 3 uppercase letters (ticker symbol, e.g. "ABC")
  #   $3 = rest of line (company name, e.g. "AcmeCorp&Inc,ExtraInfo")
  # Result:  ABC 12345 "AcmeCorp&Inc,ExtraInfo"
  $line =~ s/(^[0-9]*) ([A-Z]{3}) (.*$)/$2 $1 "$3"/;

  # --- Trim extra data after a comma ---

  # Remove a comma and everything after it to the end of the line,
  # then re-add the closing double quote (so the company name stays quoted).
  # This strips sub-fields like exchange codes appended after a comma.
  $line =~ s/,.*$/"/;

  # --- Fix camelCase words ---

  # Insert a space between a lowercase letter followed immediately by an
  # uppercase letter (e.g. "AcmeCorp" → "Acme Corp").
  # This handles company names that were stored without spaces.
  $line =~ s/([a-z])([A-Z])/$1 $2/g;

  # --- Special character cleanup ---

  # Replace ampersand '&' with the word " and "
  $line =~ s/&/ and /g;

  # Replace hyphens '-' with a space (e.g. "Coca-Cola" → "Coca Cola")
  $line =~ s/-/ /g;

  # Replace apostrophes "'" with a space (e.g. "McDonald's" → "McDonald s")
  $line =~ s/'/ /g;

  # Remove periods '.' by replacing them with a space
  # The backslash escapes the dot so it matches a literal period, not any char
  $line =~ s/\./ /g;

  # --- DOS line-ending fix ---

  # Replace DOS/Windows carriage-return character (\r, octal \15)
  # with a null character (\00) to neutralize it on Unix/Linux systems.
  $line =~ tr/\15/\00/;

  # --- Split and conditional print ---

  # Split the (now-cleaned) line into individual fields on whitespace.
  # $field1 = ticker, $field2 = number, $field3 = first word of company name
  my ($field1, $field2, $field3) = split ' ', $line;

  # If the line contains a number between 1000 and 2000 (inclusive),
  # print field1 and field2 to the terminal for inspection.
  if ($line =~ /1[0-9][0-9][0-9]/) {
    print "Line contains a number in the range 1000-2000: $line\n";
    print "--field1: $field1\n--field2: $field2\n--field3: $field3\n";
    print "-----------------------------\n";
  }

  # accumulate all lines into a variable for final output (optional, can also print directly to file)
 $output_lines .= "$line\n";

  # Write the fully transformed line to the output file
  print $OUTFILE "$line\n";
}

# print "Transformed line: $line\n";  # Debug print to console (optional) - $line is scoped to the while loop
print "All lines have been processed and written to $outfile.\n";  # Confirmation message
print "--file content:\n$output_lines";  # Print the accumulated output lines to the console (optional)

# ---------------------------------------------------------------------------
# Close both file handles cleanly
# ---------------------------------------------------------------------------

close($INFILE);
close($OUTFILE);