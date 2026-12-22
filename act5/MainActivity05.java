/*****************************************************************/
/* NAME: Sayed Jalal Sayed M Nasim                               */
/* ASGT: Activity 05                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: MainActivity05.java                                     */
/* DATE: 04/16/2026                                              */
/*****************************************************************/

import java.io.FileNotFoundException;
import java.util.ArrayList;

public class MainActivity05 {
    public static void main(String[] args) {
        try {
            test2DPoints();
            System.out.println();
            test3DPoints();
        } catch (FileNotFoundException e) {
            System.out.println("Error: " + e.getMessage());
        }
    }

    public static void test2DPoints() throws FileNotFoundException {
        PointSet set_2d = new PointSet();
        set_2d.loadFromFile("2dpoints.txt", false);

        System.out.println("Testing 2D Points:");
        System.out.println("******************");
        System.out.println("Number of points loaded: " + set_2d.size());
        printClosestPairs(set_2d);
        printFarthestPairs(set_2d);
        printCentroidInfo(set_2d);
        printDuplicates(set_2d);
    }

    public static void test3DPoints() throws FileNotFoundException {
        Point3D p1 = new Point3D(1, 2, 3);
        Point3D p2 = new Point3D(3, 4, 5);
        Point3D p3 = new Point3D(6, 7, 0);
        Point3D p4 = p1;

        System.out.println("Testing 3D Points:");
        System.out.println("******************");
        System.out.println("Objects (Points) created from Point3D class:");
        System.out.println("p1: " + p1);
        System.out.println("p2: " + p2);
        System.out.println("p3: " + p3);
        System.out.println("p4: " + p4);
        System.out.println();

        System.out.println("Comparing Point3Ds:");
        System.out.println("p1 == p1? " + (p1 == p1));
        System.out.println("p1 == p2? " + (p1 == p2));
        System.out.println("p2 == p3? " + (p2 == p3));
        System.out.println("p1 == p4? " + (p1 == p4));
        System.out.println();
        System.out.println("The distance between p1 and p2 is: " + p1.distance(p2));
        System.out.println();

        PointSet set_3d = new PointSet();
        set_3d.loadFromFile("3dpoints.txt", true);

        System.out.println("Number of 3D points loaded: " + set_3d.size());
        printClosestPairs(set_3d);
        printFarthestPairs(set_3d);
        printCentroidInfo(set_3d);
        printDuplicates(set_3d);
    }

    public static void printClosestPairs(PointSet point_set) {
        ArrayList<PointSet.PointPair> pairs = point_set.getClosestPairs();
        System.out.println("Closest Points:");
        System.out.println("***************");
        System.out.println("All points closest to each other at a minimum distance of "
                + point_set.getMinimumDistance() + " are:");
        for (int i = 0; i < pairs.size(); i++) {
            System.out.println(pairs.get(i));
        }
        System.out.println();
    }

    public static void printFarthestPairs(PointSet point_set) {
        ArrayList<PointSet.PointPair> pairs = point_set.getFarthestPairs();
        System.out.println("Farthest Points:");
        System.out.println("****************");
        System.out.println("All points farthest from each other at a maximum distance of "
                + point_set.getMaximumDistance() + " are:");
        for (int i = 0; i < pairs.size(); i++) {
            System.out.println(pairs.get(i));
        }
        System.out.println();
    }

    public static void printCentroidInfo(PointSet point_set) {
        Point center = point_set.centroid();
        Point closest = point_set.closestToCentroid();

        System.out.println("Centroid:");
        System.out.println("*********");
        System.out.println("The centroid of all points is: " + center);
        System.out.println();

        System.out.println("Point Closest to the Centroid:");
        System.out.println("*****************************");
        System.out.println("The point closest to the centroid is: " + closest);
        System.out.println("Distance to centroid: " + point_set.distanceToCentroid(closest));
        System.out.println();
    }

    public static void printDuplicates(PointSet point_set) {
        ArrayList<PointSet.DuplicateCount> duplicates = point_set.getDuplicates();
        System.out.println("Duplicate Points:");
        System.out.println("*****************");
        if (duplicates.size() == 0) {
            System.out.println("No duplicate points were found.");
        } else {
            System.out.println("The following duplicate points were found:");
            for (int i = 0; i < duplicates.size(); i++) {
                System.out.println(duplicates.get(i).getPoint() + " occurs "
                        + duplicates.get(i).getCount() + " times");
            }
        }
        System.out.println();
    }
}

