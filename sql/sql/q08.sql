SELECT g.*
FROM Guests g
WHERE g.gName <> 'John Doe'
  AND g.gID NOT IN (
    SELECT DISTINCT b1.gID
    FROM Bookings b1
    WHERE b1.hID IN (
      SELECT DISTINCT b2.hID
      FROM Bookings b2
      JOIN Guests g2 ON b2.gID = g2.gID
      WHERE g2.gName = 'John Doe'
    )
  );
