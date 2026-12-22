SELECT DISTINCT h.*
FROM Hotels h
JOIN Rooms r ON h.hID = r.hID
WHERE r.price = (
  SELECT MIN(price)
  FROM Rooms
  WHERE price > (
    SELECT MIN(price)
    FROM Rooms
  )
);
