/*****************************************************************/
/* NAME: Your Name                                               */
/* ASGT: Activity 06                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: print_async_seq.cs                                      */
/* DATE: MM/DD/YYYY                                              */
/*****************************************************************/
/* DESCRIPTION:                                                  */
/* This program demonstrates ATTEMPT 2 - Using async/await to    */
/* implement sequential order. Even though we use async and      */
/* await keywords, the program still runs sequentially because   */
/* we await each job immediately after starting it.              */
/*                                                               */
/* KEY LEARNING POINT:                                           */
/* Adding async/await does NOT automatically make code run       */
/* concurrently or faster. The way you structure your awaits     */
/* determines whether tasks overlap or run one after another.    */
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
    // Main program that simulates a print server processing jobs
    // ============================================================
    class Program
    {
        // --------------------------------------------------------
        // MAIN METHOD
        // Entry point - calls MainAsync and waits for completion
        // --------------------------------------------------------
        static void Main(string[] args)
        {
            // GetAwaiter().GetResult() blocks until MainAsync completes
            // This is needed because Main cannot be async
            MainAsync(args).GetAwaiter().GetResult();
        }

        // --------------------------------------------------------
        // MAINASYNC METHOD
        // The main async method that coordinates the print server
        // --------------------------------------------------------
        static async Task MainAsync(string[] args)
        {
            // Create a stopwatch to measure total execution time
            Stopwatch timer = Stopwatch.StartNew();

            // Create a list to hold print jobs
            List<PrintJob> jobs = new List<PrintJob>();

            // Track queue size (how many jobs are currently queued)
            int queue_size = 0;

            // Add three print jobs to the list
            jobs.Add(new PrintJob(101, "Alice", 2));   // 2 pages = ~1600ms
            jobs.Add(new PrintJob(102, "Bob", 3));     // 3 pages = ~2400ms
            jobs.Add(new PrintJob(103, "Carlos", 4));  // 4 pages = ~3200ms

            // Display startup messages
            Console.WriteLine("Print Server Simulator");
            Console.WriteLine("======================");
            Console.WriteLine("Initializing print server");

            // Simulate server initialization time (500ms delay)
            // await means: pause here until Task.Delay completes
            await Task.Delay(500);

            Console.WriteLine("print server ready");
            Console.WriteLine();

            // --------------------------------------------------------
            // MAIN LOOP: Process each job in the list
            // IMPORTANT: This is still SEQUENTIAL because we await
            // each job immediately before moving to the next one
            // --------------------------------------------------------
            foreach (PrintJob current_job in jobs)
            {
                // Job enters the queue
                queue_size++;
                Console.WriteLine("Job {0} entered queue", current_job.Id);
                Console.WriteLine("Queue size is now {0}", queue_size);

                // --------------------------------------------------------
                // CRITICAL POINT: We await immediately here
                // --------------------------------------------------------
                // This line starts the job AND WAITS for it to complete.
                // The next job cannot start until this one finishes.
                // This is WHY the program is still sequential despite
                // using async/await!
                await ProcessJobAsync(current_job);

                // Only after the job completes do we remove it
                queue_size--;
                Console.WriteLine("Job {0} removed from queue", current_job.Id);
                Console.WriteLine("Queue size is now {0}", queue_size);
                Console.WriteLine();
            }

            // All jobs are done - report total time
            Console.WriteLine("All print jobs completed.");
            timer.Stop();
            Console.WriteLine("Execution Time: {0} ms", timer.ElapsedMilliseconds);

            // Expected time: ~500ms (init) + 1600ms + 2400ms + 3200ms = ~7700ms
            // The jobs run one after another, not overlapping
        }

        // --------------------------------------------------------
        // PROCESSJOB_ASYNC METHOD
        // Simulates printing a job asynchronously
        // --------------------------------------------------------
        // PARAMETERS:
        //   job - The PrintJob to process
        // RETURNS:
        //   Task - Represents the asynchronous operation
        // --------------------------------------------------------
        static async Task ProcessJobAsync(PrintJob job)
        {
            // Announce that printing has started
            Console.WriteLine("Printer started Job {0}", job.Id);

            // Simulate printing time: 800ms per page
            // await Task.Delay pauses this method but allows other
            // async work to proceed (though we don't have any here)
            await Task.Delay(job.Pages * 800);

            // Announce that printing has completed
            Console.WriteLine("Printer completed Job {0}", job.Id);
        }
    }
}

/********************************************************************/
/* SUMMARY - Why is this still sequential?                         */
/********************************************************************/
/*
 * Even though ProcessJobAsync is marked 'async' and uses 'await',
 * the program runs sequentially because:
 *
 * 1. In the foreach loop, we call: await ProcessJobAsync(job)
 * 2. This means: start the job AND WAIT for it to finish
 * 3. Only after it finishes do we continue to the next job
 *
 * EXECUTION TIMELINE:
 * Time 0ms:     Server initializes
 * Time 500ms:   Job 101 starts
 * Time 2100ms:  Job 101 completes, Job 102 starts
 * Time 4500ms:  Job 102 completes, Job 103 starts
 * Time 7700ms:  Job 103 completes
 *
 * Total time ≈ 7700ms (sum of all jobs)
 *
 * TO MAKE IT CONCURRENT, WE WOULD NEED TO:
 * - Start all jobs first (without awaiting)
 * - Store the Task objects in a list
 * - Await them all later (e.g., with Task.WhenAll)
 *
 * See print_conc.cs for the concurrent version!
 */
/********************************************************************/
