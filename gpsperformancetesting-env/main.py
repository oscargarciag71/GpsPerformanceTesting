import utils

utils.getSerialData("data/Neo6m_data.csv")
df = utils.loadData("data/Neo6m_data.csv")
df = utils.getMercatorProjection(df)
utils.plotPrecision(df)
print(df["hdop"])
