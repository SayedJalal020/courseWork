/*****************************************************************/
/* NAME: Your Name                                               */
/* ASGT: Activity 06                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: print_error.cs                                          */
/* DATE: MM/DD/YYYY                                              */
/*****************************************************************/
/* DESCRIPTION:                                                  */
/* This program demonstrates ATTEMPT 5 - Exception handling in   */
/* asynchronous code. It shows how exceptions thrown in async    */
/* methods are stored in the Task and only observed when the     */
/* Task is awaited.                                              */
/*                                                               */
/* KEY LEARNING POINTS:                                          */
/* 1. When an async method throws an exception, the Task becomes */
/*    "faulted" and stores the exception inside it.              */
/* 2. The exception is NOT thrown immediately - it's delayed     */
/*    until you await the Task.                                  */
/* 3. Task.WhenAll will throw if ANY task fails, allowing you    */
/*    to catch exceptions from concurrent operations.            */
/* 4. Use try-catch around await or GetAwaiter().GetResult()     */
/*    to handle async exceptions.                                */
/*****************************************************************/

using System;
using System.Collections.Generic;
using System.Threading.Tasks;

namespace PrintServerActivity
{
    // ============================================================
    // CLASS: PrintJob
    // Represents a print job with an optional failure flag
    // ============================================================
    class PrintJob
    {
        public int Id;              // Unique job identifier
        public string Owner;        // Person who submitted the job
        public int Pages;           // Number of pages to print
        public bool ShouldFail;     // Simulates a job failure (e.g., paper jam)

        // Constructor to initialize a new print job
        public PrintJob(int id, string owner, int pages, bool shouldFail)
        {
            Id = id;
            Owner = owner;
            Pages = pages;
            ShouldFail = shouldFail;
        }
    }

    // ============================================================
    // CLASS: Program
    // Main program demonstrating exception handling in async code
    // ============================================================
    class Program
    {
        // --------------------------------------------------------
        // SHARED STATE (accessed by multiple concurrent tasks)
        // --------------------------------------------------------
        static int queue_size = 0;                     // Current queue size
        static readonly object queue_lock = new object();  // Lock for thread safety

        // --------------------------------------------------------
        // MAIN METHOD
        // Entry point - wraps MainAsync in try-catch
        // --------------------------------------------------------
        static void Main(string[] args)
        {
            // *** EXCEPTION HANDLING FOR ASYNC CODE ***
            // When we call GetAwaiter().GetResult() on a faulted Task,
            // the exception stored in the Task is thrown here.
            // We catch it and display a user-friendly error message.
            try
            {
                MainAsync(args).GetAwaiter().GetResult();
            }
            catch (Exception ex)
            {
                // This catch block handles exceptions from async tasks
                Console.WriteLine("Error: Job 103 failed.");
                Console.WriteLine(ex.GetType().ToString() + ": " + ex.Message);
            }
        }

        // --------------------------------------------------------
        // MAINASYNC METHOD
        // Coordinates starting jobs concurrently (one will fail)
        // --------------------------------------------------------
        static async Task MainAsync(string[] args)
        {
            // List to hold print jobs
            List<PrintJob> jobs = new List<PrintJob>();

            // List to store running Task objects
            List<Task> active_tasks = new List<Task>();

            // Add three print jobs - the third one will fail!
            jobs.Add(new PrintJob(101, "Alice", 2, false));   // Normal job
            jobs.Add(new PrintJob(102, "Bob", 3, false));     // Normal job
            jobs.Add(new PrintJob(103, "Carlos", 4, true));   // *** WILL FAIL ***

            // Display startup messages
            Console.WriteLine("Print Server Simulator");
            Console.WriteLine("======================");
            Console.WriteLine("Initializing print server");
            await Task.Delay(500);
            Console.WriteLine("print server ready");
            Console.WriteLine();

            // --------------------------------------------------------
            // Start all jobs concurrently (one will fail)
            // --------------------------------------------------------
            foreach (PrintJob job in jobs)
            {
                // Thread-safe queue updates
                lock (queue_lock)
                {
                    queue_size++;
                    Console.WriteLine("Job {0} entered queue", job.Id);
                    Console.WriteLine("Queue size is now {0}", queue_size);
                }

                // Start the job without awaiting (concurrent execution)
                active_tasks.Add(ProcessJobAsync(job));
            }

            Console.WriteLine();

            // --------------------------------------------------------
            // AWAIT ALL TASKS - This is where the exception is observed
            // --------------------------------------------------------
            // When Task.WhenAll awaits all tasks:
            // - Jobs 101 and 102 will complete successfully
            // - Job 103 will throw an exception inside ProcessJobAsync
            // - The exception is stored in Job 103's Task
            // - Task.WhenAll detects the faulted task and throws
            // - The exception propagates up to Main's try-catch
            await Task.WhenAll(active_tasks);
        }

        // --------------------------------------------------------
        // PROCESSJOB_ASYNC METHOD
        // Simulates printing a job - throws exception if job fails
        // --------------------------------------------------------
        // PARAMETERS:
        //   job - The PrintJob to process
        // RETURNS:
        //   Task - Can be in Completed state or Faulted state
        //
        // NOTE: When this method throws an exception, it doesn't
        // crash immediately. The exception is captured and stored
        // in the returned Task, which becomes "faulted".
        // --------------------------------------------------------
        static async Task ProcessJobAsync(PrintJob job)
        {
            // Announce that printing has started
            Console.WriteLine("Printer started Job {0}", job.Id);

            // Simulate printing time: 450ms per page
            await Task.Delay(job.Pages * 450);

            // --------------------------------------------------------
            // SIMULATED FAILURE POINT
            // --------------------------------------------------------
            // If this job is marked to fail (Job 103), throw an exception.
            // IMPORTANT: This exception does NOT crash the program!
            // Instead:
            // 1. The Task returned by this method becomes "faulted"
            // 2. The exception is stored inside the Task
            // 3. The exception is thrown later when the Task is awaited
            if (job.ShouldFail)
            {
                throw new InvalidOperationException("printer jam detected");
            }

            // Thread-safe completion (only reached if job succeeds)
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
/* SUMMARY - How do exceptions work in async code?                 */
/********************************************************************/
/*
 * EXCEPTION FLOW IN ASYNC CODE:
 *
 * 1. EXCEPTION IS THROWN:
 *    - ProcessJobAsync executes: throw new InvalidOperationException(...)
 *    - The method does NOT crash - it returns a faulted Task
 *
 * 2. EXCEPTION IS STORED:
 *    - The Task returned by ProcessJobAsync enters "Faulted" state
 *    - The exception is stored inside the Task.Exception property
 *    - The program continues running other tasks
 *
 * 3. EXCEPTION IS OBSERVED:
 *    - When await Task.WhenAll(active_tasks) executes
 *    - Task.WhenAll checks all tasks and finds one is faulted
 *    - The stored exception is thrown at the await point
 *
 * 4. EXCEPTION IS CAUGHT:
 *    - The exception propagates up to Main
 *    - The try-catch block around GetAwaiter().GetResult() catches it
 *    - We print a friendly error message
 *
 * EXECUTION TIMELINE:
 * Time 0ms:     Server initializes
 * Time 500ms:   All 3 jobs start concurrently
 * Time 1400ms:  Job 101 completes (2 pages × 450ms = 900ms)
 * Time 1850ms:  Job 102 completes (3 pages × 450ms = 1350ms)
 * Time 2300ms:  Job 103 finishes delay, throws exception
 *               - Task 103 becomes faulted
 *               - Exception stored in Task
 * Time 2300ms:  Task.WhenAll detects faulted task
 *               - Exception is thrown
 *               - Propagates to Main's catch block
 *               - Error message printed
 *
 * KEY DIFFERENCES FROM SYNCHRONOUS CODE:
 * - Synchronous: Exception crashes immediately at throw statement
 * - Asynchronous: Exception is stored and thrown later at await
 *
 * WHY THIS MATTERS:
 * - You can start many tasks, and if one fails, you still know
 *   which one failed and can handle it appropriately
 * - Task.WhenAll can report multiple exceptions if multiple tasks fail
 * - This allows robust error handling in concurrent programs
 */
/********************************************************************/
