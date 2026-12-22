/*****************************************************************/
/* NAME: Your Name                                               */
/* ASGT: Activity 06                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: print_status.cs                                         */
/* DATE: MM/DD/YYYY                                              */
/*****************************************************************/
/* DESCRIPTION:                                                  */
/* This program demonstrates ATTEMPT 4 - BETTER CODE             */
/* ORGANIZATION with proper method extraction and thread safety. */
/* It improves upon print_conc.cs by organizing the code into    */
/* well-named methods that each have a single clear purpose.     */
/*                                                               */
/* KEY IMPROVEMENTS OVER ATTEMPT 3:                              */
/* 1. EnterQueue() - Separates queue entry logic                 */
/* 2. HandleQueuedJobAsync() - Better name than ProcessJobAsync  */
/* 3. Cleaner separation of concerns                             */
/* 4. More maintainable and production-ready code                */
/*                                                               */
/* THREAD SAFETY:                                                */
/* Uses 'lock (queue_lock)' to ensure thread-safe access to      */
/* queue_size when multiple concurrent tasks try to update it.   */
/*****************************************************************/

using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Threading.Tasks;

namespace PrintServerActivity
{
    // ============================================================
    // CLASS: PrintJob
    // Represents a single print job with an ID, owner, and page count
    // ============================================================
    class PrintJob
    {
        public int Id;          // Unique job identifier
        public string Owner;    // Person who submitted the job
        public int Pages;       // Number of pages to print

        // Constructor to initialize a new print job
        public PrintJob(int id, string owner, int pages)
        {
            Id = id;
            Owner = owner;
            Pages = pages;
        }
    }

    // ============================================================
    // CLASS: Program
    // Main program demonstrating well-organized concurrent code
    // ============================================================
    class Program
    {
        // --------------------------------------------------------
        // SHARED STATE (accessed by multiple concurrent tasks)
        // --------------------------------------------------------
        // Lock object for thread-safe access to queue_size
        // IMPORTANT: Always declare the lock object first, before
        // the data it protects. This is a common C# convention.
        static readonly object queue_lock = new object();

        // Tracks how many jobs are currently in the queue
        static int queue_size = 0;

        // --------------------------------------------------------
        // MAIN METHOD
        // Entry point - calls MainAsync and waits for completion
        // --------------------------------------------------------
        static void Main(string[] args)
        {
            // GetAwaiter().GetResult() blocks until MainAsync completes
            MainAsync(args).GetAwaiter().GetResult();
        }

        // --------------------------------------------------------
        // MAINASYNC METHOD
        // Coordinates the print server simulation
        // --------------------------------------------------------
        static async Task MainAsync(string[] args)
        {
            // Create a stopwatch to measure total execution time
            Stopwatch timer = Stopwatch.StartNew();

            // List to hold print jobs
            List<PrintJob> jobs = new List<PrintJob>();

            // List to store running Task objects for concurrent execution
            List<Task> active_tasks = new List<Task>();

            // Add three print jobs to the list
            jobs.Add(new PrintJob(101, "Alice", 3));   // 3 pages = ~1350ms
            jobs.Add(new PrintJob(102, "Bob", 5));     // 5 pages = ~2250ms
            jobs.Add(new PrintJob(103, "Carlos", 4));  // 4 pages = ~1800ms

            // Display startup messages
            Console.WriteLine("Print Server Simulator");
            Console.WriteLine("======================");
            Console.WriteLine("Initializing print server");

            // Simulate server initialization time (500ms delay)
            await Task.Delay(500);

            Console.WriteLine("print server ready");
            Console.WriteLine();

            // --------------------------------------------------------
            // MAIN LOOP: Queue jobs and start processing concurrently
            // --------------------------------------------------------
            // Notice how the code reads more clearly now:
            // 1. EnterQueue(job) - Job enters the queue
            // 2. HandleQueuedJobAsync(job) - Job is handled
            // This separation makes the code easier to understand!
            foreach (PrintJob job in jobs)
            {
                // Add job to queue using dedicated method
                // This encapsulates the queue management logic
                EnterQueue(job);

                // Start handling the job asynchronously
                // We DON'T await it here, so jobs run concurrently
                // Store the Task so we can await all of them later
                active_tasks.Add(HandleQueuedJobAsync(job));
            }

            Console.WriteLine();

            // Wait for all jobs to complete
            // This ensures all concurrent tasks finish before we exit
            await Task.WhenAll(active_tasks);

            Console.WriteLine();
            Console.WriteLine("All print jobs completed.");
            timer.Stop();
            Console.WriteLine("Execution Time: {0} ms", timer.ElapsedMilliseconds);

            // Expected time: ~500ms (init) + ~2250ms (longest job) = ~2750ms
        }

        // --------------------------------------------------------
        // ENTERQUEUE METHOD
        // Adds a job to the queue in a thread-safe manner
        // --------------------------------------------------------
        // PARAMETERS:
        //   job - The PrintJob entering the queue
        //
        // DESIGN PRINCIPLE: Single Responsibility
        // This method does ONE thing: manages queue entry.
        // By extracting this logic into its own method, we:
        // - Make the code more readable
        // - Make it easier to modify queue behavior later
        // - Follow the principle of separation of concerns
        // --------------------------------------------------------
        static void EnterQueue(PrintJob job)
        {
            // *** THREAD-SAFE SECTION ***
            // The lock ensures only one thread can execute this block
            // at a time, preventing race conditions on queue_size.
            //
            // WHY WE NEED THIS:
            // Multiple jobs might try to enter the queue at nearly
            // the same time. Without the lock, two threads could:
            // 1. Both read queue_size = 0
            // 2. Both increment to 1
            // 3. Both write 1 (incorrect! should be 2)
            //
            // The lock prevents this by ensuring mutual exclusion.
            lock (queue_lock)
            {
                queue_size++;
                Console.WriteLine("Job {0} entered queue", job.Id);
                Console.WriteLine("Queue size is now {0}", queue_size);
            }
        }

        // --------------------------------------------------------
        // HANDLEQUEUEDJOB_ASYNC METHOD
        // Processes a queued job asynchronously
        // --------------------------------------------------------
        // PARAMETERS:
        //   job - The PrintJob to process
        // RETURNS:
        //   Task - Represents the asynchronous operation
        //
        // DESIGN PRINCIPLE: Descriptive Naming
        // The name "HandleQueuedJobAsync" is more descriptive than
        // "ProcessJobAsync" - it tells us this method specifically
        // handles jobs that are already in the queue.
        // --------------------------------------------------------
        static async Task HandleQueuedJobAsync(PrintJob job)
        {
            // Announce that printing has started
            Console.WriteLine("Printer started Job {0}", job.Id);

            // Simulate printing time: 450ms per page
            // This is an async delay, allowing other jobs to run
            await Task.Delay(job.Pages * 450);

            // *** THREAD-SAFE SECTION ***
            // Multiple jobs may complete at nearly the same time.
            // The lock ensures only one job updates queue_size at once,
            // preventing incorrect counts or garbled console output.
            lock (queue_lock)
            {
                Console.WriteLine("Printer completed Job {0}", job.Id);
                queue_size--;
                Console.WriteLine("Job {0} removed from queue", job.Id);
                Console.WriteLine("Queue size is now {0}", queue_size);
            }
        }
    }
}

/********************************************************************/
/* SUMMARY - Code Organization and Best Practices                   */
/********************************************************************/
/*
 * WHY IS THIS VERSION BETTER ORGANIZED?
 *
 * 1. METHOD EXTRACTION:
 *    - EnterQueue() isolates queue entry logic
 *    - HandleQueuedJobAsync() focuses on job processing
 *    - Each method has a single, clear responsibility
 *
 * 2. DESCRIPTIVE NAMING:
 *    - "EnterQueue" clearly states what it does
 *    - "HandleQueuedJobAsync" is more descriptive than "ProcessJobAsync"
 *    - Good names make code self-documenting
 *
 * 3. SEPARATION OF CONCERNS:
 *    - Queue management (EnterQueue) is separate from
 *    - Job processing (HandleQueuedJobAsync)
 *    - This makes the code easier to modify and test
 *
 * 4. THREAD SAFETY:
 *    - lock (queue_lock) protects shared state
 *    - Prevents race conditions when multiple tasks run concurrently
 *    - Ensures queue_size is always accurate
 *
 * EXECUTION TIMELINE:
 * Time 0ms:     Server initializes
 * Time 500ms:   All jobs enter queue quickly
 * Time 500ms:   Job 101 starts (3 pages = 1350ms)
 * Time 500ms:   Job 102 starts (5 pages = 2250ms)
 * Time 500ms:   Job 103 starts (4 pages = 1800ms)
 * Time 1850ms:  Job 101 completes (shortest)
 * Time 2300ms:  Job 103 completes
 * Time 2750ms:  Job 102 completes (longest)
 *
 * Total time ≈ 2750ms (concurrent execution)
 *
 * COMPARISON WITH PREVIOUS VERSIONS:
 * - print_seq.cs: ~7200ms (sequential, blocking)
 * - print_async_seq.cs: ~7200ms (async but still sequential)
 * - print_conc.cs: ~2750ms (concurrent, but less organized)
 * - print_status.cs: ~2750ms (concurrent AND well-organized)
 *
 * BEST PRACTICES DEMONSTRATED:
 * ✓ Single Responsibility Principle (each method does one thing)
 * ✓ Descriptive naming (code reads like English)
 * ✓ Thread safety (proper use of locks)
 * ✓ Async/await for concurrent operations
 * ✓ Separation of concerns (queue vs. processing logic)
 *
 * This version shows how to write PRODUCTION-QUALITY async code
 * that is both efficient and maintainable!
 */
/********************************************************************/
