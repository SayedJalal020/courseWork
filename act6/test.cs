/*****************************************************************/
/* NAME: Your Name                                               */
/* ASGT: Activity 06                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: test.cs                                                 */
/* DATE: MM/DD/YYYY                                              */
/*****************************************************************/
/* DESCRIPTION:                                                  */
/* This is a starter/test program demonstrating the basic        */
/* structure of async/await in C#. It shows how to create a      */
/* simple async program with Task-based operations.              */
/*                                                               */
/* KEY CHARACTERISTICS:                                          */
/* - Uses async/await keywords for asynchronous operations       */
/* - Demonstrates Task.Delay for non-blocking waits              */
/* - Shows proper Main method setup for async programs           */
/* - Creates simple PrintJob objects to represent work items     */
/*                                                               */
/* PURPOSE:                                                      */
/* This starter program serves as a foundation for understanding */
/* async/await in C# before moving to more complex scenarios     */
/* like concurrent processing or error handling.                 */
/*****************************************************************/

using System;
using System.Collections.Generic;
using System.Threading.Tasks;  // Required for async/await and Task

namespace PrintServerStarter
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
    // Main program demonstrating async/await starter concepts
    // ============================================================
    class Program
    {
        // --------------------------------------------------------
        // MAIN METHOD
        // Entry point - synchronous Main calls async MainAsync
        // --------------------------------------------------------
        // C# requires Main to be synchronous (not async), so we
        // use this pattern to run async code from Main:
        // 1. Call MainAsync (which returns a Task)
        // 2. Use GetAwaiter().GetResult() to wait synchronously
        static void Main(string[] args)
        {
            MainAsync(args).GetAwaiter().GetResult();
        }

        // --------------------------------------------------------
        // METHOD: MainAsync
        // The actual async main logic of the program
        // --------------------------------------------------------
        // This method is declared 'async' and returns Task, which
        // allows us to use 'await' inside it.
        static async Task MainAsync(string[] args)
        {
            // Create a list to hold print jobs
            List<PrintJob> jobs = new List<PrintJob>();

            // Display startup messages
            Console.WriteLine("C# Starter Program");
            Console.WriteLine("==================");
            Console.WriteLine("Creating sample print jobs...");
            Console.WriteLine();

            // --------------------------------------------------------
            // CREATE SAMPLE JOBS
            // --------------------------------------------------------
            // Add three sample print jobs to demonstrate basic structure
            jobs.Add(new PrintJob(201, "Ada", 2));      // 2-page job
            jobs.Add(new PrintJob(202, "Grace", 4));    // 4-page job
            jobs.Add(new PrintJob(203, "Linus", 3));    // 3-page job

            // --------------------------------------------------------
            // DISPLAY ALL JOBS
            // --------------------------------------------------------
            // Loop through and display details of each job
            foreach (PrintJob job in jobs)
            {
                Console.WriteLine("Job {0} submitted by {1} for {2} pages",
                    job.Id, job.Owner, job.Pages);
            }

            Console.WriteLine();
            Console.WriteLine("Printing a short preview queue:");

            // --------------------------------------------------------
            // DISPLAY QUEUE PREVIEW
            // --------------------------------------------------------
            // Show a simplified view of the queue
            foreach (PrintJob job in jobs)
            {
                Console.WriteLine("-> Job {0} from {1}", job.Id, job.Owner);
            }

            Console.WriteLine();
            Console.WriteLine("Processing one sample job...");

            // --------------------------------------------------------
            // PROCESS ONE JOB ASYNCHRONOUSLY
            // --------------------------------------------------------
            // The 'await' keyword here means:
            // - Call ProcessSampleJobAsync
            // - Wait for it to complete without blocking the thread
            // - Continue execution after it finishes
            await ProcessSampleJobAsync(jobs[0]);

            Console.WriteLine();
            Console.WriteLine("Done.");
        }

        // --------------------------------------------------------
        // METHOD: ProcessSampleJobAsync
        // Asynchronously processes a single print job
        // --------------------------------------------------------
        // This method demonstrates:
        // - async keyword in method signature
        // - Task return type (async method that doesn't return a value)
        // - await with Task.Delay for non-blocking wait
        static async Task ProcessSampleJobAsync(PrintJob job)
        {
            Console.WriteLine("Starting Job {0}", job.Id);

            // --------------------------------------------------------
            // NON-BLOCKING DELAY: Task.Delay
            // --------------------------------------------------------
            // Task.Delay creates a delay without blocking the thread.
            // The 'await' keyword means:
            // - This method pauses here
            // - The thread is freed to do other work
            // - After the delay, execution resumes at the next line
            // 
            // Simulates printing time: 300ms per page
            await Task.Delay(job.Pages * 300);

            Console.WriteLine("Finished Job {0}", job.Id);
        }
    }
}

/********************************************************************/
/* SUMMARY - Async/Await Starter Concepts                           */
/********************************************************************/
/*
 * KEY ASYNC/AWAIT CONCEPTS DEMONSTRATED:
 *
 * 1. ASYNC KEYWORD:
 *    - Marks a method as asynchronous
 *    - Allows the use of 'await' inside the method
 *    - Method must return Task, Task<T>, or void (avoid void)
 *
 * 2. AWAIT KEYWORD:
 *    - Pauses method execution at that point
 *    - Frees the thread to do other work
 *    - Resumes execution when the awaited operation completes
 *    - Can only be used in async methods
 *
 * 3. TASK.DELAY vs THREAD.SLEEP:
 *    - Task.Delay: Non-blocking, returns a Task, use with await
 *    - Thread.Sleep: Blocking, freezes the entire thread
 *    - Task.Delay is preferred in async code
 *
 * 4. TASK RETURN TYPE:
 *    - Task: Async method that returns no value (like void)
 *    - Task<T>: Async method that returns a value of type T
 *    - Example: async Task<int> GetNumberAsync() { ... }
 *
 * 5. MAIN METHOD PATTERN:
 *    - C# Main cannot be async (language limitation)
 *    - Use pattern: MainAsync().GetAwaiter().GetResult()
 *    - Alternative: Main can be 'async Task' in C# 7.1+
 *
 * EXECUTION FLOW IN THIS PROGRAM:
 * 1. Main() calls MainAsync() and waits for completion
 * 2. MainAsync creates and displays sample jobs
 * 3. MainAsync awaits ProcessSampleJobAsync for the first job
 * 4. ProcessSampleJobAsync uses Task.Delay (non-blocking wait)
 * 5. After delay completes, execution continues
 * 6. Program ends when MainAsync completes
 *
 * ADVANTAGES OF ASYNC/AWAIT:
 * + Thread is not blocked during waits
 * + Better resource utilization
 * + Enables concurrent operations
 * + Cleaner code than manual threading
 * + Built-in exception handling
 *
 * COMMON MISTAKES TO AVOID:
 * - Forgetting 'await' (creates unawaited task)
 * - Mixing Thread.Sleep with async code
 * - Using async void (except for event handlers)
 * - Blocking on async code with .Result or .Wait()
 *
 * NEXT STEPS:
 * - See print_async_seq.cs for sequential async processing
 * - See print_conc.cs for concurrent async processing
 * - See print_error.cs for error handling in async code
 */
/********************************************************************/
