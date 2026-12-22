# NAME: Your Name
# ASGT: Activity 07
# ORGN: CSUB - CMPS 3500
# FILE: test.py
# DATE: MM/DD/YYYY
# DESCRIPTION: Beginner warm-up program for students who are new to Python.


def print_header():
    """
    Prints a simple header to the console.
    This is the first thing the user sees when the program runs.
    """
    print("Python Starter Program")
    print("======================")  # Separator line for visual clarity


def create_example_events():
    """
    Creates a list of example events and prints each one as it is added.
    
    An 'event' here is just a string that describes something a user did.
    We store all events in a list so we can work with them later.
    
    Returns:
        events (list): A list of event description strings.
    """
    events = []  # Start with an empty list — we will add items to it below
    print("Creating example events...")
    print()  # Print a blank line for readability

    # Each block below adds one event to the list and prints a confirmation
    events.append("user opened the app")
    print("Event 1: user opened the app")

    events.append("user typed a number")
    print("Event 2: user typed a number")

    events.append("user clicked add")
    print("Event 3: user clicked add")
    print()  # Blank line before returning

    return events  # Send the completed list back to whoever called this function


def show_events(events):
    """
    Displays all events stored in the list, one per line.
    Also prints the total number of events at the end.
    
    Parameters:
        events (list): The list of event strings to display.
    """
    print("Displaying all events:")

    # Loop through every item in the list and print it with a dash prefix
    for event in events:
        print("- " + event)

    print()  # Blank line after the list

    # len() returns the number of items in the list
    # str() converts that number to a string so we can concatenate it
    print("Total events: " + str(len(events)))
    print()


def main():
    """
    Entry point of the program.
    Calls each function in order to run the full program.
    """
    print_header()                   # Step 1: Show the header
    events = create_example_events() # Step 2: Build the list of events
    show_events(events)              # Step 3: Display the events
    print("Done.")                   # Step 4: Signal that the program has finished


# This block ensures main() only runs when this file is executed directly,
# not when it is imported as a module into another file.
main()
