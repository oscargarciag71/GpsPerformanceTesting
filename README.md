# GpsPerformanceTesting


This repo tests the performance of the GNSS module NEO6M.

Dynamic test:

The experiment is conducted on a ferry from Sardinia to Barcelona. It is assumed that the ferry keeps a constant speed and heading over the timespan of the data collection. Data is collected for a period of 10 and 30 seconds. The first 30 seconds of data are discarted to avoid aberrations upon startup. The following 10 minutes of data are collected. The NEO6M module outputs latitude, longitude, speed, heading and horizontal dilution. Speed and heading as output by the module are, according to documentation, calculated based on Doppler shift of the GNSS satellite signals. However, it is also possible to calculate speed and heading based on the difference between two consecutive latitude and longitude points in Mercator projection divided by the difference in time. 

The following plots compare these two Doppler and Mercator speeds and headings.
