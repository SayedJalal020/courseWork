SELECT DISTINCT g.*
FROM Guests g
JOIN Bookings b ON g.gID = b.gID
JOIN Rooms r ON b.hID = r.hID AND b.rID = r.rID
WHERE r.price > 1000;
