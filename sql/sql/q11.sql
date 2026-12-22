SELECT g.gID, g.gName, g.email
FROM Guests g
JOIN Bookings b ON g.gID = b.gID
GROUP BY g.gID, g.gName, g.email
HAVING COUNT(DISTINCT b.hID) = (
  SELECT COUNT(*)
  FROM Hotels
);
