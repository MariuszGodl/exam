
# coding: utf-8

# In[1]:

from pyspark.sql import SparkSession
from pyspark.sql.functions import avg, hour, date_format, col, from_unixtime, unix_timestamp
from pyspark.sql.types import DoubleType

# In[2]:

# Create SparkSession
spark = SparkSession.builder \
    .appName("TaxiMapReduce") \
    .getOrCreate()


# In[3]:

# Read CSV file
path = "LLC.csv"
df = spark.read.options(inferSchema = True, header = False).csv(path)

# In[4]:
#_c2 tpep_dropoff_datetime The date and time when the meter was disengaged
#_c13 Tip_amount Tip amount – This field is automatically populated for credit card tips. Cash tips are not included.
columnsDf = df.select('_c2', '_c13').withColumnRenamed('_c2', 'datetime').withColumnRenamed('_c13', 'tip')

# Convert tip_amount to DoubleType
CleanDf = columnsDf.withColumn("tip", columnsDf["tip"].cast(DoubleType()))
CleanDf.show(10)


# In[5]:

# Extract hour and day of week from tpep_dropoff_datetime
CleanDf1 = CleanDf.withColumn("hour", hour(from_unixtime(unix_timestamp('datetime', 'yyyy-MM-dd HH:mm')))).withColumn("day_of_week", date_format(from_unixtime(unix_timestamp('datetime', 'yyyy-MM-dd HH:mm')), 'EEE')).drop('datetime')
CleanDf1.show(10)


# In[7]:

avgTipDf = CleanDf1.groupBy('day_of_week', 'hour').avg('tip')
#avgTipDf.filter('day == "Sun"').sort('hour', desc=False).show(24)
avgTipDf.show(24)
# Calculate average tip_amount by result
#avg_tip_df_hour = CleanDf1.groupBy("hour").agg(avg("tip").alias("avg_tip_amount"))
#avg_tip_df_hour.show(24)

# In[8]:

# Order by hour
ordered_avg_tip_df = avg_tip_df_hour.orderBy("hour")
ordered_avg_tip_df.show(24)

# In[9]:

maxTipDf = avgTipDf.groupBy('hour').max('avg(tip)').withColumnRenamed('max(avg(tip))', 'avg(tip)')
groupList = ['hour', 'avg(tip)']
maxDayTipDf = maxTipDf.join(avgTipDf, groupList).sort('hour', desc = False).withColumnRenamed('avg(tip)', 'tip').select('hour', 'day', 'tip')
maxDayTipDf.show(24)
# %%


# In[10]:

path = "LLC.csv"
startDf = spark.read.options(inferSchema=True, header=False).csv(path)
#startDf.show(10)

columnsDf = startDf.select('_c2', '_c13').withColumnRenamed('_c2', 'datetime').withColumnRenamed('_c13', 'tip')
#columnsDf.show(10)
from pyspark.sql.functions import hour, date_format
hourDayDf = columnsDf.withColumn('day', date_format('datetime', 'EEE')).withColumn('hour', hour('datetime')).drop('datetime')
#hourDayDf.show(10)

avgTipDf = hourDayDf.groupBy('day', 'hour').avg('tip')

# #### Task2
maxTipDf = avgTipDf.groupBy('hour').max('avg(tip)').withColumnRenamed('max(avg(tip))', 'avg(tip)')
groupList = ['hour', 'avg(tip)']
maxDayTipDf = maxTipDf.join(avgTipDf, groupList).sort('hour', desc = False).withColumnRenamed('avg(tip)', 'tip').select('hour', 'day', 'tip')
maxDayTipDf.show(24)
# %%