SELECT DISTINCT g.*
FROM Guests g
JOIN Bookings b ON g.gID = b.gID
JOIN Hotels h ON b.hID = h.hID
WHERE h.city = 'New York City'
  AND b.checkIn < '2001-09-11'
  AND b.checkOut > '2001-09-08';
