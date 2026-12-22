SELECT h.hID, h.hName, h.city
FROM Hotels h
JOIN Rooms r ON h.hID = r.hID
WHERE r.price > 1000
GROUP BY h.hID, h.hName, h.city
HAVING COUNT(*) >= 2;
