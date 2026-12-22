SELECT h.hName,
       COUNT(r.rID) AS numberOfRooms,
       MAX(r.price) AS mostExpensiveRoom,
       MIN(r.price) AS leastExpensiveRoom,
       AVG(r.price) AS averageRoomPrice
FROM Hotels h
JOIN Rooms r ON h.hID = r.hID
GROUP BY h.hID, h.hName;
