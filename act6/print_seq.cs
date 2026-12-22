/*****************************************************************/
/* NAME: Your Name                                               */
/* ASGT: Activity 06                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: print_seq.cs                                            */
/* DATE: MM/DD/YYYY                                              */
/*****************************************************************/
/* DESCRIPTION:                                                  */
/* This program demonstrates ATTEMPT 1 - BASELINE SEQUENTIAL     */
/* execution. Jobs are processed one at a time, with each job    */
/* completely finishing before the next one starts.              */
/*                                                               */
/* KEY CHARACTERISTICS:                                          */
/* - Uses Thread.Sleep (blocking, not async)                     */
/* - Jobs run in strict order: Job 101 → Job 102 → Job 103       */
/* - Total time = sum of all job times                           */
/* - Simple and predictable, but slow                            */
/*                                                               */
/* PURPOSE:                                                      */
/* This version serves as a baseline to compare against the      */
/* async/await and concurrent versions. It shows the simplest    */
/* approach but also the slowest execution time.                 */
/*****************************************************************/
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Threading;  // For Thread.Sleep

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
    // Main program that simulates sequential print job processing
    // ============================================================
    class Program
    {
        // --------------------------------------------------------
        // MAIN METHOD
        // Entry point - runs everything synchronously/sequentially
        // --------------------------------------------------------
        static void Main(string[] args)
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
            // Thread.Sleep BLOCKS the entire program - nothing else can run
            Thread.Sleep(500);

            Console.WriteLine("print server ready");
            Console.WriteLine();

            // --------------------------------------------------------
            // MAIN LOOP: Process each job sequentially
            // --------------------------------------------------------
            // Each job completely finishes before the next one starts.
            // This is simple but inefficient for independent tasks.
            foreach (PrintJob current_job in jobs)
            {
                // Job enters the queue
                queue_size++;
                Console.WriteLine("Job {0} entered queue", current_job.Id);
                Console.WriteLine("Queue size is now {0}", queue_size);
                Console.WriteLine("Printer started Job {0}", current_job.Id);

                // --------------------------------------------------------
                // BLOCKING DELAY: Thread.Sleep
                // --------------------------------------------------------
                // Thread.Sleep BLOCKS the entire program for the specified time.
                // During this time:
                // - The program is frozen and cannot do anything else
                // - No other jobs can start
                // - The CPU thread is completely idle
                // This simulates printing time: 800ms per page
                Thread.Sleep(current_job.Pages * 800);

                // Job completes and leaves the queue
                Console.WriteLine("Printer completed Job {0}", current_job.Id);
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
            // Each job waits for the previous one to completely finish
        }
    }
}

/********************************************************************/
/* SUMMARY - Sequential Execution Characteristics                   */
/********************************************************************/
/*
 * EXECUTION TIMELINE:
 * Time 0ms:     Program starts, server initializes
 * Time 500ms:   Job 101 enters queue and starts immediately
 * Time 2100ms:  Job 101 completes, Job 102 enters queue and starts
 * Time 4500ms:  Job 102 completes, Job 103 enters queue and starts
 * Time 7700ms:  Job 103 completes, program ends
 *
 * Total time ≈ 7700ms (sum of all jobs + initialization)
 *
 * KEY CHARACTERISTICS:
 * 1. BLOCKING: Thread.Sleep freezes the entire program
 * 2. SEQUENTIAL: Jobs run one after another, never overlapping
 * 3. SIMPLE: Easy to understand and predict
 * 4. SLOW: Total time = sum of all individual job times
 *
 * ADVANTAGES:
 * + Very simple code with no complexity
 * + Predictable output order
 * + No threading or synchronization issues
 * + Easy to debug
 *
 * DISADVANTAGES:
 * - Inefficient: CPU is idle during Thread.Sleep
 * - Slow: Jobs could potentially run in parallel
 * - Doesn't scale: Adding more jobs linearly increases time
 * - Not realistic: Real print servers handle multiple jobs
 *
 * WHEN TO USE THIS APPROACH:
 * - Jobs must run in strict order (one depends on another)
 * - Simplicity is more important than performance
 * - You're dealing with a single-job-at-a-time constraint
 *
 * COMPARISON WITH OTHER VERSIONS:
 * - print_async_seq.cs: Uses async/await but still sequential (~7700ms)
 * - print_conc.cs: Concurrent execution, much faster (~3000ms)
 * - This version is the slowest but simplest baseline
 */
/********************************************************************/
