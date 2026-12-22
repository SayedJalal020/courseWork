# NAME: Sayed Jalal Sayed M Nasim
# ASGT: Activity 07
# ORGN: CSUB - CMPS 3500
# FILE: EventLoggerCLI.py
# DATE: 05/05/2026

events = []
LOG_FILE = "events.txt"


def display_message(message):
    print(message)


def display_error(message):
    print("Error:", message)


def display_help():
    display_message("Commands: add, load, clear_memory, clear, count, save, delete, print,")
    display_message("          search, sort, reset, size, stats, end")


def add_memory_list():
    value = input("Enter a number: ")

    try:
        number = int(value)
    except ValueError:
        display_error("Please enter a valid integer.")
    else:
        if number <= 0:
            display_error("Please enter a positive integer greater than zero.")
            return
        events.append(number)
        display_message("Added number to memory list: " + str(number))


def print_memory_list():
    if len(events) == 0:
        display_message("Memory list is empty. Use 'add' to add events first.")
        return

    display_message("Memory list contents (" + str(len(events)) + " event(s)):")
    for index, event in enumerate(events, start=1):
        display_message("  " + str(index) + ". " + str(event))
    display_message("")


def count_log_events():
    display_message("Total events currently stored in memory list: " + str(len(events)))


def save_to_log():
    if len(events) == 0:
        display_error("Cannot save to log file: memory list is empty. Add events first.")
        return

    log_file = None

    try:
        log_file = open(LOG_FILE, "a")
        for event in events:
            log_file.write(str(event) + "\n")
    except OSError:
        display_error("Could not save events to log file '" + LOG_FILE + "'.")
    else:
        display_message(
            "Successfully saved "
            + str(len(events))
            + " event(s) from memory list to log file '"
            + LOG_FILE
            + "'."
        )
    finally:
        if log_file is not None:
            log_file.close()


def load_from_log():
    log_file = None

    try:
        log_file = open(LOG_FILE, "r")
        data = log_file.read()
    except FileNotFoundError:
        display_error("Log file '" + LOG_FILE + "' could not be found. Use 'save' to create it first.")
    else:
        display_message("Loaded log file '" + LOG_FILE + "' successfully. Contents:")
        display_message(data)
    finally:
        if log_file is not None:
            log_file.close()


def delete_last_entry():
    try:
        removed_event = events.pop()
    except IndexError:
        display_error("Cannot delete from memory list: it is already empty.")
    else:
        display_message("Deleted last entry from memory list: " + str(removed_event))


def clear_memory_list():
    events.clear()
    display_message("Memory list cleared successfully. All events removed.")


def clear_log_event():
    log_file = None

    try:
        log_file = open(LOG_FILE, "w")
    except OSError:
        display_error("Could not clear log file '" + LOG_FILE + "'.")
    else:
        display_message("Log file '" + LOG_FILE + "' cleared successfully.")
    finally:
        if log_file is not None:
            log_file.close()


def search_memory_list():
    value = input("Enter a number to search for: ")

    try:
        number = int(value)
    except ValueError:
        display_error("Search value must be a valid integer.")
    else:
        matches = events.count(number)
        if matches == 0:
            display_message("Value " + str(number) + " was not found in the memory list.")
        else:
            display_message("Value " + str(number) + " found " + str(matches) + " time(s) in the memory list.")
        print_memory_list()


def sort_memory_list():
    if len(events) == 0:
        display_message("Memory list is empty. Nothing to sort.")
        return

    events.sort()
    display_message("Memory list sorted in ascending order.")
    print_memory_list()


def reset_program_state():
    events.clear()
    display_message("Program state reset. Memory list is now empty.")
    display_message("Note: '" + LOG_FILE + "' on disk was not deleted.")


def size_memory_list():
    display_message("Current size of memory list: " + str(len(events)) + " item(s).")


def stats_memory_list():
    if len(events) == 0:
        display_message("Memory list is empty. No statistics to show.")
        return

    try:
        average = sum(events) / len(events)
    except ZeroDivisionError:
        display_error("Cannot calculate statistics because the memory list is empty.")
    else:
        display_message("Memory list statistics:")
        display_message("  Minimum : " + str(min(events)))
        display_message("  Maximum : " + str(max(events)))
        display_message("  Sum     : " + str(sum(events)))
        display_message("  Average : " + format(average, ".2f"))


def main():
    display_message("Event Logger CLI")
    display_message("================")
    display_help()

    while True:
        command = input("\nCommand: ").strip().lower()

        if command == "add":
            add_memory_list()
        elif command == "load":
            load_from_log()
        elif command == "clear_memory":
            clear_memory_list()
        elif command == "clear":
            clear_log_event()
        elif command == "count":
            count_log_events()
        elif command == "save":
            save_to_log()
        elif command == "delete":
            delete_last_entry()
        elif command == "print":
            print_memory_list()
        elif command == "search":
            search_memory_list()
        elif command == "sort":
            sort_memory_list()
        elif command == "reset":
            reset_program_state()
        elif command == "size":
            size_memory_list()
        elif command == "stats":
            stats_memory_list()
        elif command == "end":
            display_message("Goodbye.")
            break
        else:
            display_error("Unknown command.")


if __name__ == "__main__":
    main()

