create table teachers (
	tno varchar(10) primary key,
	tname varchar(10),
	title varchar(10),
	city varchar(10),
	supno varchar(10) references teachers
);

create table students (
	sno varchar(10) primary key,
	sname varchar(10),
	syear varchar(10),
	city varchar(10)
);

create table ts (
	tno varchar(10) references teachers,
	sno varchar(10) references students,
	hrs int,
	primary key (tno, sno)
);

insert into teachers (tno, tname, title, city, supno)
values ('T1','Blake','Prof.','London',null), ('T2','Smith','PhD','Glasgow','T1'), ('T3','Jones','Prof.','London','T1'),
       ('T4','Clark','PhD','Liverpool','T3'), ('T5','Adams','MSc','Bristol','T4')

insert into students (sno, sname, syear, city)
values ('S1','Henry','1975','London'), ('S2','Jones','1980','Davos'), ('S3','Johnson','1983','Dublin'),
       ('S4','Higgins','1984','London'), ('S5','Ford','1990','Bristol'), ('S6','Hopkins','1990','Adelaide')

insert into ts (tno, sno, hrs)
values ('T1','S1',64), ('T1','S2',64), ('T2','S2',100), ('T2','S3',120), ('T2','S4',120), ('T3','S1',32), ('T3','S2',36),
       ('T3','S3',60), ('T3','S5',72), ('T4','S1',96), ('T4','S3',96), ('T4','S5',96), ('T5','S6',32)

/*
drop table if exists ts
drop table if exists students
drop table if exists teachers
*/

--1.
select count(*) from students where sname like 'A%'
--2.
select city, count(*) as totalstudents from students group by city
--3.
select tno from teachers where not exists (select * from ts where teachers.tno = ts.tno)
--4.
select count(*) from teachers where exists (select * from ts where teachers.tno = ts.tno)
--5.
select count(*) from teachers where not exists (select * from ts where teachers.tno = ts.tno)
--6.
select tname, sum(hrs) as totalhrs from teachers join ts on ts.tno = teachers.tno group by tname order by tname
--7.
select students.sno, sname, sum(hrs) as totalhrs from students join ts on ts.sno = students.sno group by students.sno, students.sname order by totalhrs desc
--8.
select tno, title, tname from teachers where tno = (select top 1 supno from teachers group by supno order by count(*) desc)
--9.
select tno, title, tname from teachers where supno is null
--10.
select distinct teachers.tno, tname from teachers join ts on ts.tno = teachers.tno where ((select count(*) from ts where ts.tno = teachers.tno) > 3)
--11.
--create view musi byæ w oddzielnym pliku ¿eby dzia³a³
create view Teachings as
	select ts.tno, ts.sno, ts.hrs, students.sname, teachers.title, teachers.tname
		from ts join teachers on ts.tno = teachers.tno join students on ts.sno = students.sno

--select * from Teachings
--drop view Teachings
--12.
select city, count(*) from (select city from students union all select city from teachers) as cities group by cities.city
--13.
select * into ts_archive from ts
delete from ts

-- select * from ts_archive
-- select * from ts
-- drop table if exists ts_archive

--14.
select teachers.tno, title, tname from teachers join students on teachers.city = students.city and exists (select * from ts where teachers.tno = ts.tno and students.sno = ts.sno)
--15.
select syear, count(*) as totalstudents from students group by syear order by totalstudents desc