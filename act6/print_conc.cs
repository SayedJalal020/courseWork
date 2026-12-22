/*****************************************************************/
/* NAME: Your Name                                               */
/* ASGT: Activity 06                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: print_conc.cs                                           */
/* DATE: MM/DD/YYYY                                              */
/*****************************************************************/
/* DESCRIPTION:                                                  */
/* This program demonstrates ATTEMPT 3 - TRUE CONCURRENT         */
/* execution using async/await. Unlike the previous versions,    */
/* this one starts ALL jobs first (without awaiting), then       */
/* waits for them to complete together using Task.WhenAll.       */
/*                                                               */
/* KEY LEARNING POINT:                                           */
/* To achieve concurrency, you must START tasks without          */
/* awaiting them immediately. Store the Task objects, then       */
/* await them all together. This allows tasks to overlap and     */
/* run simultaneously, dramatically reducing total time.         */
/*                                                               */
/* THREAD SAFETY:                                                */
/* Uses 'lock' to protect queue_size from race conditions when   */
/* multiple tasks try to update it at the same time.             */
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
    // Main program that simulates concurrent print job processing
    // ============================================================
    class Program
    {
        // --------------------------------------------------------
        // SHARED STATE (accessed by multiple concurrent tasks)
        // --------------------------------------------------------
        // These must be static so all tasks can access the same values

        // Tracks how many jobs are currently in the queue
        static int queue_size = 0;

        // Lock object for thread-safe access to queue_size
        // When multiple tasks run concurrently, they might try to
        // update queue_size at the same time, causing race conditions.
        // The 'lock' statement prevents this.
        static readonly object queue_lock = new object();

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
        // Coordinates starting all jobs concurrently
        // --------------------------------------------------------
        static async Task MainAsync(string[] args)
        {
            // Create a stopwatch to measure total execution time
            Stopwatch timer = Stopwatch.StartNew();

            // List to hold print jobs
            List<PrintJob> jobs = new List<PrintJob>();

            // *** CRITICAL DIFFERENCE FROM PREVIOUS VERSIONS ***
            // This list will store Task objects representing running jobs.
            // We'll start all jobs first, then await them all together.
            List<Task> active_tasks = new List<Task>();

            // Add three print jobs to the list
            jobs.Add(new PrintJob(101, "Alice", 4));   // 4 pages = ~2000ms
            jobs.Add(new PrintJob(102, "Bob", 2));     // 2 pages = ~1000ms
            jobs.Add(new PrintJob(103, "Carlos", 5));  // 5 pages = ~2500ms

            // Display startup messages
            Console.WriteLine("Print Server Simulator");
            Console.WriteLine("======================");
            Console.WriteLine("Initializing print server");

            // Simulate server initialization time (500ms delay)
            await Task.Delay(500);

            Console.WriteLine("print server ready");
            Console.WriteLine();

            // --------------------------------------------------------
            // MAIN LOOP: Start all jobs WITHOUT awaiting them
            // --------------------------------------------------------
            // This is the KEY to concurrent execution!
            foreach (PrintJob job in jobs)
            {
                // Thread-safe update of queue_size
                // lock ensures only one task modifies queue_size at a time
                lock (queue_lock)
                {
                    queue_size++;
                    Console.WriteLine("Job {0} entered queue", job.Id);
                    Console.WriteLine("Queue size is now {0}", queue_size);
                }

                // *** CRITICAL DIFFERENCE ***
                // We call ProcessJobAsync but DON'T await it immediately!
                // Instead, we store the Task object in active_tasks.
                // This allows the job to START running in the background.
                // The loop continues immediately to start the next job.
                active_tasks.Add(ProcessJobAsync(job));
            }

            Console.WriteLine();

            // --------------------------------------------------------
            // AWAIT ALL TASKS TOGETHER
            // --------------------------------------------------------
            // Task.WhenAll waits for ALL tasks to complete.
            // Since all jobs are already running concurrently,
            // the total time is determined by the LONGEST job,
            // not the SUM of all jobs!
            await Task.WhenAll(active_tasks);

            Console.WriteLine();
            Console.WriteLine("All print jobs completed.");
            timer.Stop();
            Console.WriteLine("Execution Time: {0} ms", timer.ElapsedMilliseconds);

            // Expected time: ~500ms (init) + ~2500ms (longest job) = ~3000ms
            // Compare to sequential: ~500ms + 2000ms + 1000ms + 2500ms = ~6000ms
            // Concurrent is about 2x faster!
        }

        // --------------------------------------------------------
        // PROCESSJOB_ASYNC METHOD
        // Simulates printing a job asynchronously
        // --------------------------------------------------------
        // PARAMETERS:
        //   job - The PrintJob to process
        // RETURNS:
        //   Task - Represents the asynchronous operation
        //
        // NOTE: This method may be called by multiple tasks at the
        // same time, so we must use 'lock' when accessing shared data.
        // --------------------------------------------------------
        static async Task ProcessJobAsync(PrintJob job)
        {
            // Announce that printing has started
            // (No lock needed - each job has its own ID)
            Console.WriteLine("Printer started Job {0}", job.Id);

            // Simulate printing time: 500ms per page
            // While this job is "printing" (waiting), other jobs
            // can also be printing at the same time!
            await Task.Delay(job.Pages * 500);

            // *** THREAD-SAFE SECTION ***
            // Multiple jobs may complete at nearly the same time.
            // The lock ensures only one task updates queue_size at once.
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
/* SUMMARY - How does concurrent execution work?                   */
/********************************************************************/
/*
 * This version achieves TRUE CONCURRENCY by:
 *
 * 1. Starting all jobs WITHOUT awaiting them immediately:
 *    active_tasks.Add(ProcessJobAsync(job));
 *
 * 2. Storing Task objects in a list (active_tasks)
 *
 * 3. Awaiting all tasks together:
 *    await Task.WhenAll(active_tasks);
 *
 * EXECUTION TIMELINE:
 * Time 0ms:     Server initializes
 * Time 500ms:   Jobs enter queue rapidly
 * Time 500ms:   Job 101 starts (4 pages = 2000ms)
 * Time 500ms:   Job 102 starts (2 pages = 1000ms)
 * Time 500ms:   Job 103 starts (5 pages = 2500ms)
 * Time 1500ms:  Job 102 completes (shortest)
 * Time 2500ms:  Job 101 completes
 * Time 3000ms:  Job 103 completes (longest)
 *
 * Total time ≈ 3000ms (determined by longest job, not sum)
 *
 * COMPARISON:
 * Sequential:  ~6000ms (sum of all jobs)
 * Concurrent:  ~3000ms (longest job only)
 * Speedup:     2x faster!
 *
 * THREAD SAFETY:
 * - 'lock (queue_lock)' prevents race conditions
 * - Without locks, multiple tasks updating queue_size at the
 *   same time could produce incorrect values or garbled output
 * - The lock keyword ensures mutual exclusion: only one task
 *   can be inside the locked section at any given moment
 */
/********************************************************************/
