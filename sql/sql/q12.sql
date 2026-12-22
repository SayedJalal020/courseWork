SELECT g.gID, g.gName, g.email
FROM Guests g
JOIN Bookings b ON g.gID = b.gID
JOIN Hotels h ON b.hID = h.hID
WHERE h.city = 'LA'
GROUP BY g.gID, g.gName, g.email
HAVING COUNT(DISTINCT b.hID) = (
  SELECT COUNT(*)
  FROM Hotels
  WHERE city = 'LA'
);
