SELECT city
FROM Hotels
GROUP BY city
HAVING COUNT(*) >= 2;
