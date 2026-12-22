/*****************************************************************/
/* NAME: Your Name                                               */
/* ASGT: Activity 05                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: MainPoint.java                                          */
/* DATE: MM/DD/YYYY                                              */
/*****************************************************************/

public class MainPoint {
    public static void main(String[] args) {
        // The default constructor initializes the point to (0, 0).
        // If no constructor arguments are given, Java calls the no-argument constructor.
        Point origin = new Point();

        // Each call to new Point(...) allocates a separate object in memory.
        // p2 and p3 have the same coordinates but are two distinct objects.
        Point p1 = new Point(1, 2);
        Point p2 = new Point(3, 4);
        Point p3 = new Point(3, 4);

        // p4 is NOT a copy of p1 -- it is a second reference to the same object.
        // Any mutation through p1 will also be visible through p4.
        Point p4 = p1;

        double d12;

        System.out.println("\nObjects (Points) created from Point class:");
        System.out.println("origin: " + origin);
        System.out.println("p1: " + p1);
        System.out.println("p2: " + p2);
        System.out.println("p3: " + p3);
        System.out.println("p4: " + p4);

        // == tests reference equality: do both variables point to the SAME object in memory?
        // Notice that p2 == p3 is false even though they hold the same coordinates.
        System.out.println("\nComparing Points:");
        System.out.println("p1 == p1? " + (p1 == p1));
        System.out.println("p1 == p2? " + (p1 == p2));
        System.out.println("p2 == p3? " + (p2 == p3));
        System.out.println("p1 == p4? " + (p1 == p4));  // true: p4 is an alias for p1

        // distance() uses the Euclidean formula: sqrt((x2-x1)^2 + (y2-y1)^2)
        d12 = p1.distance(p2);
        System.out.println("\nThe distance between p1 and p2 is: " + d12 + "\n");

        // Mutating the object that p1 refers to also changes what we see through p4.
        System.out.println("\nSetting new coordinates for point 1:");
        p1.setX(-99);
        p1.setY(-1);
        System.out.println("p1: " + p1);

        System.out.println("\nChanging some values at the object level:");

        /*
         * p1 and p4 still refer to the same object here.
         * Calling setX through p1 mutates that shared object,
         * so p4 will reflect the change as well.
         */
        p1.setX(5);

        /*
         * Reassigning p1 makes it point to a brand-new object.
         * p4 is unaffected -- it still refers to the original object
         * (now with x=5 from the mutation above).
         * This is a key difference between reassignment and mutation.
         */
        p1 = new Point(7, 8);

        System.out.println("p1: " + p1);
        System.out.println("p4: " + p4);

        // equals() tests value equality: do the two objects hold the same coordinates?
        // Unlike ==, equals() returns true for p2 and p3 because their fields match.
        System.out.println("p1.equals(p1)? " + p1.equals(p1));
        System.out.println("p1.equals(p2)? " + p1.equals(p2));
        System.out.println("p2.equals(p3)? " + p2.equals(p3));  // true: same coordinates
        System.out.println("p1.equals(p4)? " + p1.equals(p4));
    }
}

    
    

