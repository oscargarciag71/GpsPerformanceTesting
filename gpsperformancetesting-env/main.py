import utils
import matplotlib.pyplot as plt


message = (
    0x06,
    0x01,
    0x03,
    0x00,
    0x01,
    0x12,
    0x02,
)
# utils.checksumCalculator(message)
# ground_truth = (39.226667, 9.235804)
# utils.getSerialData("data/Neo6m_data_with_sbas.csv")
df = utils.loadData("data/Neo6m_data_with_sbas.csv")
# df = utils.getMercatorProjection(df)
# utils.plotPrecision(df)
# print(df["hdop"])

utils.plotTime(df)
