# NAME: Your Name
# ASGT: Activity 07
# ORGN: CSUB - CMPS 3500
# FILE: BrokenEventLoggerCLI.py
# DATE: MM/DD/YYYY
# DESCRIPTION: Broken CLI event logger for tracing exceptions and event bugs.
#
# NOTE FOR STUDENTS:
#   This file contains intentional bugs for you to find and fix.
#   As you read through the code, look for:
#     1. Missing exception handling (crashes instead of showing a friendly error)
#     2. An invalid file path that will always raise an exception
#     3. A copy-paste bug in the main() command dispatcher
#   Use the comments below as hints to guide your debugging.

# Global list that holds all numbers added during the current session.
events = []


def add_event():
    """
    Prompts the user to enter a number and adds it to the events list.

    BUG: int() will raise a ValueError if the user types something that is
    not a valid integer (e.g., letters or a decimal number).
    There is no try/except here to catch that error, so the program will
    crash instead of showing a friendly message.
    
    FIX: Wrap the int() call in a try/except ValueError block.
    """
    value = input("Enter a number: ")
    number = int(value)   # BUG: crashes with ValueError on non-integer input
    events.append(number) # Append the converted number to the global list
    print("Added number:", number)


def load_events():
    """
    Opens a file and prints its contents to the console.

    BUG 1: The file path "/invalid_folder/events.txt" does not exist.
    This will always raise a FileNotFoundError (or PermissionError on Windows).
    There is no try/except to handle it, so the program will crash.

    BUG 2: The file is opened but never closed. If an exception occurs
    after open() succeeds, the file handle will be leaked.

    FIX: Use a try/except/finally block (or a 'with' statement) and
    replace the path with a valid filename such as "events.txt".
    """
    f = open("/invalid_folder/events.txt", "r")  # BUG: invalid path — always fails
    data = f.read()
    print("Loaded file contents:")
    print(data)
    # BUG: f.close() is never called — the file handle is never released


def clear_events():
    """
    Removes all items from the events list.

    list.clear() empties the list in place without creating a new list object.
    This function has no bugs — use it as a reference for correct implementation.
    """
    events.clear()
    print("Events cleared successfully.")


def count_events():
    """
    Prints how many events are currently stored in memory.

    len() returns the number of items in a list.
    This function has no bugs — use it as a reference for correct implementation.
    """
    print("There are currently", len(events), "events in memory.")


def main():
    """
    Entry point and main loop of the CLI application.

    BUG: In the command dispatcher below, the 'clear' branch calls
    load_events() instead of clear_events(). This is a copy-paste error —
    typing 'clear' will attempt to load the (broken) file instead of
    clearing the event list.

    FIX: Change the 'clear' branch to call clear_events().
    """
    print("Event Logger CLI")
    print("================")  # Visual separator
    print("Commands: add, load, clear, count, end")

    # Keep looping until the user types 'end'
    while True:
        # .strip() removes extra whitespace; .lower() makes input case-insensitive
        command = input("\nCommand: ").strip().lower()

        if command == "add":
            add_event()
        elif command == "load":
            load_events()
        elif command == "clear":
            load_events()    # BUG: should call clear_events() instead
        elif command == "count":
            count_events()
        elif command == "end":
            print("Goodbye.")
            break            # Exit the while loop, ending the program
        else:
            print("Unknown command.")


# Only call main() when this script is run directly.
# If another file imports this module, main() will NOT run automatically.
if __name__ == "__main__":
    main()
