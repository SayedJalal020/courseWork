/*****************************************************************/
/* NAME: Sayed Jalal Sayed M Nasim                               */
/* ASGT: Activity 05                                             */
/* ORGN: CSUB - CMPS 3500                                        */
/* FILE: Point3D.java                                            */
/* DATE: 04/16/2026                                              */
/*****************************************************************/

public class Point3D extends Point {
    private int z;

    public Point3D() {
        this(0, 0, 0);
    }

    public Point3D(int x, int y, int z) {
        super(x, y);
        setZ(z);
    }

    public int getZ() {
        return z;
    }

    public void setZ(int z) {
        this.z = z;
    }

    @Override
    public double distance(Point p2) {
        if (p2 instanceof Point3D) {
            Point3D other = (Point3D) p2;
            int dx = getX() - other.getX();
            int dy = getY() - other.getY();
            int dz = this.z - other.z;
            return Math.sqrt(dx * dx + dy * dy + dz * dz);
        }

        return super.distance(p2);
    }

    @Override
    public boolean equals(Object other) {
        if (other == null) {
            return false;
        }

        if (other == this) {
            return true;
        }

        if (!(other instanceof Point3D)) {
            return false;
        }

        Point3D p2 = (Point3D) other;
        return getX() == p2.getX() && getY() == p2.getY() && this.z == p2.z;
    }

    @Override
    public int hashCode() {
        int result = 17;
        result = 31 * result + getX();
        result = 31 * result + getY();
        result = 31 * result + z;
        return result;
    }

    @Override
    public String toString() {
        return "(" + getX() + "," + getY() + "," + z + ")";
    }
}

