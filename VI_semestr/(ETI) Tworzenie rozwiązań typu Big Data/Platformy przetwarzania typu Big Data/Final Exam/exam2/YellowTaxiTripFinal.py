
# coding: utf-8

# In[1]:


import findspark
findspark.init()


# In[2]:


import pyspark


# In[3]:


from pyspark.sql import SparkSession

spark = SparkSession.builder.getOrCreate()


# In[4]:


#path = "/user/adampap/final/LLC"
# path = "/user/adampap/final/VeriFone"
# startDf = spark.read.options(inferSchema=True, header=False).csv(path)
# startDf.show(10)
path = "LLC.csv"
startDf = spark.read.options(inferSchema=True, header=False).csv(path)
startDf.show(10)


# In[5]:


#_c2 tpep_dropoff_datetime The date and time when the meter was disengaged
#_c13 Tip_amount Tip amount – This field is automatically populated for credit card tips. Cash tips are not included.
columnsDf = startDf.select('_c2', '_c13').withColumnRenamed('_c2', 'datetime').withColumnRenamed('_c13', 'tip')
columnsDf.show(10)


# In[6]:


from pyspark.sql.functions import hour, date_format


# In[7]:


hourDayDf = columnsDf.withColumn('day', date_format('datetime', 'EEE')).withColumn('hour', hour('datetime')).drop('datetime')
hourDayDf.show(10)


# #### Task1

# In[8]:


avgTipDf = hourDayDf.groupBy('day', 'hour').avg('tip')
avgTipDf.filter('day == "Wt"').sort('hour', desc=False).show(24)
#partial output - only Friday


# #### Task2

# In[9]:


maxTipDf = avgTipDf.groupBy('hour').max('avg(tip)').withColumnRenamed('max(avg(tip))', 'avg(tip)')
groupList = ['hour', 'avg(tip)']
maxDayTipDf = maxTipDf.join(avgTipDf, groupList).sort('hour', desc = False).withColumnRenamed('avg(tip)', 'tip').select('hour', 'day', 'tip')
maxDayTipDf.show(24)