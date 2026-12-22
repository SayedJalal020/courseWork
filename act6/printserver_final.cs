/*****************************************************************/
/* NAME: Your Name                                               */
/* ASGT: Activity 06                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: printserver_final.cs                                    */
/* DATE: 04/27/2026                                              */
/*****************************************************************/
/* DESCRIPTION:                                                  */
/* Final asynchronous print server simulator. The program starts */
/* several print jobs before awaiting all results, keeps live    */
/* queue status, and measures the total execution time.          */
/*****************************************************************/

using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Threading.Tasks;

namespace PrintServerActivity
{
    class PrintJob
    {
        public int Id;
        public string Owner;
        public int Pages;
        public int Priority;

        public PrintJob(int id, string owner, int pages, int priority)
        {
            Id = id;
            Owner = owner;
            Pages = pages;
            Priority = priority;
        }
    }

    class Program
    {
        static readonly object queue_lock = new object();
        static readonly List<PrintJob> print_queue = new List<PrintJob>();

        static void Main(string[] args)
        {
            MainAsync(args).GetAwaiter().GetResult();
        }

        static async Task MainAsync(string[] args)
        {
            Stopwatch timer = Stopwatch.StartNew();
            List<Task> active_tasks = new List<Task>();
            List<PrintJob> jobs = CreatePrintJobs();

            Console.WriteLine("Print Server Simulator");
            Console.WriteLine("======================");
            Console.WriteLine("Initializing print server");
            await Task.Delay(500);
            Console.WriteLine("print server ready");
            Console.WriteLine();

            foreach (PrintJob job in jobs)
            {
                EnterQueue(job);
            }

            Console.WriteLine();

            foreach (PrintJob job in jobs)
            {
                active_tasks.Add(PrintJobAsync(job));
            }

            Console.WriteLine();

            await Task.WhenAll(active_tasks);

            Console.WriteLine();
            Console.WriteLine("All print jobs completed.");
            timer.Stop();
            Console.WriteLine("Execution Time: {0} ms", timer.ElapsedMilliseconds);
        }

        static List<PrintJob> CreatePrintJobs()
        {
            List<PrintJob> jobs = new List<PrintJob>();

            jobs.Add(new PrintJob(101, "Alice", 4, 2));
            jobs.Add(new PrintJob(102, "Bob", 2, 1));
            jobs.Add(new PrintJob(103, "Carlos", 5, 3));
            jobs.Add(new PrintJob(104, "Dana", 3, 1));

            jobs.Sort(ComparePriority);
            return jobs;
        }

        static int ComparePriority(PrintJob first_job, PrintJob second_job)
        {
            int priority_order = first_job.Priority.CompareTo(second_job.Priority);

            if (priority_order != 0)
            {
                return priority_order;
            }

            return first_job.Id.CompareTo(second_job.Id);
        }

        static void EnterQueue(PrintJob job)
        {
            lock (queue_lock)
            {
                print_queue.Add(job);
                Console.WriteLine("Job {0} entered queue", job.Id);
                Console.WriteLine("Queue size is now {0}", print_queue.Count);
            }
        }

        static async Task PrintJobAsync(PrintJob job)
        {
            Console.WriteLine("Printer started Job {0}", job.Id);

            await Task.Delay(job.Pages * 500);

            lock (queue_lock)
            {
                Console.WriteLine("Printer completed Job {0}", job.Id);
                print_queue.Remove(job);
                Console.WriteLine("Job {0} removed from queue", job.Id);
                Console.WriteLine("Queue size is now {0}", print_queue.Count);
            }
        }
    }
}

