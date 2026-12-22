SELECT h.hName,
       SUM(DATEDIFF(b.checkOut, b.checkIn) * r.price) AS totalSales
FROM Hotels h
JOIN Bookings b ON h.hID = b.hID
JOIN Rooms r ON b.hID = r.hID AND b.rID = r.rID
WHERE b.checkIn >= '2000-01-01'
  AND b.checkOut <= '2009-12-31'
GROUP BY h.hID, h.hName;
