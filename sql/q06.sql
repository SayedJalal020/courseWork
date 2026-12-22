SELECT DISTINCT g.*
FROM Guests g
JOIN Bookings b ON g.gID = b.gID
JOIN Hotels h ON b.hID = h.hID
WHERE h.hName = 'Great Northern Hotel'
  AND b.checkIn <= '1989-03-26'
  AND b.checkOut >= '1989-02-24'
  AND g.gName <> 'Dale Cooper';
