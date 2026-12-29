-- Zadanka SQLowe z bazy School2.

-- NIE podglądajcie tych rozwiązań przed próbą ich rozwiązania - jeśli chcecie
-- zdać, najpierw sensownie spróbujcie rozwiązać to na własną rękę. Jeśli nie
-- wychodzi, wtedy zaglądać tutaj.

-- Wszystkie zapytania poprawnie wykonywały się w PostgreSQL 9.6, mogą wymagać
-- drobnych modyfikacji pod Microsoft SQL Serverem.

-- ----------

-- 1:
SELECT cno, cname FROM courses WHERE studyear = 1;

-- 2:
SELECT COUNT(sname) FROM students WHERE sname LIKE 'J%';

-- 3:
SELECT COUNT(sno), city FROM students GROUP BY city;

-- 4:
SELECT DISTINCT teachers.tno, teachers.tname, teachers.title, courses.cno, courses.cname
FROM tsc
INNER JOIN teachers ON tsc.tno = teachers.tno
INNER JOIN courses ON tsc.cno = courses.cno;

-- 5:
SELECT studyear, grade, COUNT(grade)
FROM tsc INNER JOIN courses ON tsc.cno = courses.cno
GROUP BY grade, studyear
ORDER BY studyear, grade;

-- 6:
SELECT tno FROM teachers
WHERE tno NOT IN (SELECT tno FROM tsc
                  WHERE cno IN (SELECT cno FROM courses
                  	            WHERE studyear = 1));

-- 7:
SELECT tno FROM teachers
WHERE tno NOT IN (SELECT tno FROM tsc
                  LEFT JOIN courses ON tsc.cno = courses.cno
                  WHERE studyear = 1);
-- Albo:
SELECT tno
FROM (SELECT tno, MIN(studyear) AS MinStudyYear
      FROM tsc
      LEFT JOIN courses ON tsc.cno = courses.cno
      GROUP BY tno) AS SillyTable WHERE MinStudyYear != 1;

-- 8:
SELECT studyear, AVG(grade) AS avgrade
FROM tsc
JOIN courses ON tsc.cno = courses.cno
GROUP BY studyear
ORDER BY avgrade DESC
LIMIT 1;

-- 9:
SELECT COUNT(teachers.tno) FROM teachers
LEFT JOIN tsc ON teachers.tno = tsc.tno
WHERE cno IS NULL;
-- Albo:
SELECT COUNT(tno) FROM teachers
WHERE tno NOT IN (SELECT tno FROM tsc);

-- 10:
SELECT studyear, SUM(hours) FROM tsc
JOIN courses ON tsc.cno = courses.cno
GROUP BY studyear;

-- 11:
SELECT students.sno, sname, average
FROM (SELECT students.sno, students.sname, AVG(grade) AS average
      FROM tsc
      INNER JOIN students on students.sno = tsc.sno
      GROUP BY students.sno) AS StudentAverages
ORDER BY average DESC
LIMIT 1;
-- Albo:
SELECT students.sno, students.sname, AVG(grade) FROM tsc
LEFT JOIN students ON students.sno = tsc.sno
HAVING AVG(grade) = (SELECT AVG(grade) FROM tsc
                     GROUP BY sno
                     ORDER BY 1 DESC
                     LIMIT 1)
GROUP BY students.sno, students.sname;

-- 12:
SELECT students.sno, students.sname, AVG(grade)
FROM students
FULL JOIN tsc ON students.sno = tsc.sno
GROUP BY students.sno, students.sname
ORDER BY 3 DESC;

-- 13:
SELECT tno, tname, title FROM teachers
WHERE tno = (SELECT supno FROM (SELECT supno, COUNT(supno)
                                FROM teachers
                                WHERE supno IS NOT NULL
                                GROUP BY supno
                                ORDER BY 2 DESC
                                LIMIT 1) AS lol);

-- 14:
SELECT tno, tname, title FROM teachers WHERE supno IS NULL;

-- 15:
SELECT tno, tname FROM teachers
WHERE tno in (SELECT tno FROM (SELECT tno, COUNT(DISTINCT cno)
                               FROM tsc
                               GROUP BY tno
                               HAVING COUNT(DISTINCT cno) > 3) AS TempTable);

-- 16:
SELECT sno, sname FROM students
WHERE sno IN (SELECT sno FROM tsc WHERE grade = 5);

-- 17:
-- DROP VIEW Temp;
CREATE VIEW Temp AS (SELECT students.sno, sname, cno, grade FROM students
                     RIGHT JOIN tsc ON students.sno = tsc.sno
                     WHERE (cno, grade) IN (SELECT cno, MAX(grade)
                                            FROM tsc
                                            GROUP BY cno));

SELECT * FROM Temp;
SELECT COUNT(DISTINCT cno) FROM Temp;

-- 18:
SELECT COUNT(DISTINCT sno) FROM tsc
WHERE cno = (SELECT cno FROM courses
             WHERE cname = 'Mathematics'
             AND studyear = 2);

-- 19:
-- DROP VIEW Task19
CREATE VIEW Task19 AS (SELECT tsc.tno, tname, title, tsc.sno, sname, tsc.cno, cname FROM tsc
                       LEFT JOIN teachers ON tsc.tno = teachers.tno
                       LEFT JOIN students ON tsc.sno = students.sno
                       LEFT JOIN courses  ON tsc.cno = courses.cno);

SELECT * FROM Task19;

-- 20:
SELECT city, COUNT(city)
FROM (SELECT city FROM teachers
      UNION ALL
      SELECT city FROM students) AS Temp1
GROUP BY city;

-- 21:
SELECT teachers.tno, teachers.tname FROM teachers
LEFT JOIN (SELECT tno, AVG(grade) AS AvgGrade
           FROM tsc
           GROUP BY tno) AS TeacherGradeAvgs ON teachers.tno = TeacherGradeAvgs.tno
ORDER BY AvgGrade ASC
LIMIT 1;
-- Albo:
SELECT tno, tname FROM teachers
WHERE tno = (SELECT tno
             FROM (SELECT tno, AVG(grade) FROM tsc
                   GROUP BY tno
                   ORDER BY 2 ASC
                   LIMIT 1) AS temp1);

-- 22:
CREATE TABLE TSC_Archive (
  tno int NOT NULL,
  sno int NOT NULL,
  cno int NOT NULL,
  tname varchar(50),
  sname varchar(50),
  cname varchar(50),
  grade float,
  PRIMARY KEY (tno, sno, cno)
);

INSERT INTO TSC_Archive (
  SELECT tsc.tno, tsc.sno, tsc.cno,
         teachers.tname, students.sname,
         courses.cname, tsc.grade
  FROM tsc
  LEFT JOIN teachers ON tsc.tno = teachers.tno
  LEFT JOIN students ON tsc.sno = students.sno
  LEFT JOIN courses ON tsc.cno = courses.cno);

SELECT * from TSC_Archive;

-- Do NOT do this c:
-- -- TRUNCATE TABLE tsc;

-- 23:
-- DROP VIEW Task23A;
CREATE VIEW Task23A AS (
  SELECT courses.cno AS cno,
         courses.cname AS cname,
         AVG(tsc.grade) AS AvgGrade
  FROM courses
  LEFT JOIN tsc ON courses.cno = tsc.cno
  GROUP BY courses.cno);

SELECT cno, cname FROM Task23A
WHERE AvgGrade > (SELECT AVG(AvgGrade) from Task23A);

-- Albo:

-- DROP VIEW Task23B;
CREATE VIEW Task23B AS (
  SELECT cno, AVG(grade) AS AvgGrade
  FROM tsc GROUP BY cno);

SELECT courses.cno, cname, AVG(grade)
FROM courses
LEFT JOIN tsc ON tsc.cno = courses.cno
GROUP BY 1, 2
HAVING AVG(grade) > (SELECT AVG(AvgGrade) FROM Task23B);

-- 24:
SELECT tno, title, tname FROM teachers
WHERE city in (SELECT city FROM students
               LEFT JOIN tsc ON students.sno = tsc.sno
               LEFT JOIN courses ON tsc.cno = courses.cno
               WHERE courses.studyear = 1);
-- Albo:
SELECT DISTINCT teachers.tno, title, tname FROM teachers
INNER JOIN students ON teachers.city = students.city
LEFT JOIN tsc ON students.sno = tsc.sno
LEFT JOIN courses ON tsc.cno = courses.cno
WHERE courses.studyear = 1;

-- 25:
SELECT cno, cname
FROM courses
WHERE cno IN (SELECT cno
              FROM (SELECT COUNT(sno) AS studcount, cno
                    FROM tsc
                    GROUP BY cno
                    ORDER BY 1 ASC
                    LIMIT 1) AS Task25A);
-- Albo:
SELECT cno, cname
FROM courses
WHERE cno = (SELECT cno FROM (SELECT cno, COUNT(sno)
                              FROM tsc
                              GROUP BY cno
                              HAVING (cno, COUNT(sno)) = (SELECT cno, COUNT(sno)
                                                          FROM tsc
                                                          GROUP BY cno
                                                          ORDER BY 2 ASC
                                                          LIMIT 1)) AS Task25B);

-- 26:
SELECT syear, AVG(grade)
FROM students
LEFT JOIN tsc ON students.sno = tsc.sno
GROUP BY syear
ORDER BY 2 DESC;

-- fin. enjoy.
-- Rysiek Knop, Kuba Kuchta
