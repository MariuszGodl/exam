use School2;

create table TEACHERS
(
   TNO CHAR(20) PRIMARY KEY,
   TNAME CHAR(20),
   TITLE CHAR(20),
   CITY CHAR(20),
   SUPNO CHAR(20) REFERENCES TEACHERS
);
create table STUDENTS
(
   SNO CHAR(20) PRIMARY KEY,
   SNAME CHAR(20),
   SYEAR INT,
   CITY CHAR(20)
);
create table COURSES
(
   CNO CHAR(20) PRIMARY KEY,
   CNAME CHAR(20),
   STUDYEAR INT
);
create table TSC
(
   TNO CHAR(20) REFERENCES TEACHERS,
   SNO CHAR(20) REFERENCES STUDENTS,
   CNO CHAR(20) REFERENCES COURSES,
   HOURS INT,
   GRADE FLOAT
   PRIMARY KEY (TNO, SNO, CNO)
);

INSERT INTO TEACHERS
   VALUES ('T1','Blake','Prof.','London', NULL);

INSERT INTO TEACHERS
   VALUES ('T2','Smith','PhD','Glasgow', 'T1');

INSERT INTO TEACHERS
   VALUES ('T3','Jones','Prof.','London', 'T1');

INSERT INTO TEACHERS
   VALUES ('T4','Clark','PhD','Liverpool', 'T3');

INSERT INTO TEACHERS
   VALUES ('T5','Adamns','MSc','Bristol', 'T4');

   
INSERT INTO STUDENTS
   VALUES ('S1','Henry','1975','London');

INSERT INTO STUDENTS
   VALUES ('S2','Jones','1980','Davos');
   
INSERT INTO STUDENTS
   VALUES ('S3','Johnson','1983','Dublin');
   
INSERT INTO STUDENTS
   VALUES ('S4','Higgins','1984','London');
   
INSERT INTO STUDENTS
   VALUES ('S5','Ford','1990','Bristol');
   
INSERT INTO STUDENTS
   VALUES ('S6','Hopkins','1990','Adelaide');
   
   
   
INSERT INTO COURSES
   VALUES ('C1','Mathematics', 1);
   
INSERT INTO COURSES
   VALUES ('C2','Mathematics', 2);

INSERT INTO COURSES
   VALUES ('C3','Physics', 2);

INSERT INTO COURSES
   VALUES ('C4','English', 1);
   
INSERT INTO COURSES
   VALUES ('C5','Chemistry', 2);

  INSERT INTO COURSES
   VALUES ('C6','Fuckintoshe', 3); 
   
INSERT INTO TSC
   VALUES ('T1','S1','C1',40, 5.0);
   
INSERT INTO TSC
   VALUES ('T1','S1','C2',24, 2.0);
   
INSERT INTO TSC
   VALUES ('T1','S2','C1',64, 3.5);
   
INSERT INTO TSC
   VALUES ('T2','S2','C3',100, 3.3);
 
INSERT INTO TSC
   VALUES ('T2','S3','C2',100, 4.5);
 
 INSERT INTO TSC
   VALUES ('T2','S3','C3',20, 4.0);
 
 INSERT INTO TSC
   VALUES ('T2','S4','C2',90, 2.0);
 
 INSERT INTO TSC
   VALUES ('T2','S4','C3',30, 3.0);
 
 INSERT INTO TSC
   VALUES ('T3','S1','C4',32, 3.0);
 
 INSERT INTO TSC
   VALUES ('T3','S2','C4',36, 2.0);
 
 INSERT INTO TSC
   VALUES ('T3','S3','C4',60, 5.0);
 
 INSERT INTO TSC
   VALUES ('T3','S5','C4',72, 4.5);

INSERT INTO TSC
   VALUES ('T4','S1','C1',60,3.5);
   
INSERT INTO TSC
   VALUES ('T4','S1','C3',36,3.5);
   
INSERT INTO TSC
   VALUES ('T4','S3','C1',60,3.0);
   
INSERT INTO TSC
   VALUES ('T4','S3','C3',36,3.0);
   
INSERT INTO TSC
   VALUES ('T4','S5','C1',96,4.0);
   
INSERT INTO TSC
   VALUES ('T5','S6','C5',32,4.0);
 