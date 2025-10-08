import serial
import pandas as pd
from datetime import datetime
import matplotlib.pyplot as plt
import numpy as np
from pyproj import Transformer
from datetime import datetime, timedelta
import time


def getSerialData(destination="data/gps_data.csv"):
    # Always open with context manager (auto-closes on exit)

    data = []

    with serial.Serial("/dev/cu.usbserial-A5069RR4", 115200, timeout=1) as ser:
        ser.setDTR(False)  # prevent resetting the ESP32
        ser.setRTS(False)
        time.sleep(2)

        ser.reset_input_buffer()  # Clear any junk data from boot/reset

        start_time = datetime.now()
        end_time = start_time + timedelta(seconds=10)
        print("Collecting GPS data 5 seconfds... Press Ctrl+C to stop early.")

        while datetime.now() < end_time:
            line = ser.readline().decode(errors="ignore").strip()
            try:
                uspd, uhdg, nspd, nhdg, lat, lon, time_str = line.split(",")
                uspd, uhdg, nspd, nhdg, lat, lon = (
                    float(uspd),
                    float(uhdg),
                    float(nspd),
                    float(nhdg),
                    float(lat),
                    float(lon),
                )
                time_val = datetime.strptime(time_str, "%H:%M:%S").time()
                print(f"{lat},{lon},{time_val}")
                data.append(
                    {
                        "latitude": lat,
                        "longitude": lon,
                        "uspd": uspd,
                        "uhdg": uhdg,
                        "nspd": nspd,
                        "nhdg": nhdg,
                        "time": time_val,
                    }
                )

            except ValueError:
                print(f"Malformed line: {line}")
                continue

        print(f"Collected {len(data)} data points.")
    df = pd.DataFrame(data)
    df.to_csv(destination, index=False)
    print(f"Data saved to {destination}")


def getSerialData2(destination="data/gps_data.csv"):
    ser = serial.Serial(
        "/dev/cu.usbserial-A5069RR4", 115200, timeout=1
    )  # Adjust COM port
    ser.setDTR(False)  # prevent resetting the ESP32
    ser.setRTS(False)
    # Give ESP32 a moment to reset after opening serial
    time.sleep(1)
    ser.reset_input_buffer()
    data = []

    start_time = datetime.now()
    end_time = start_time + timedelta(seconds=5)

    print("Collecting GPS data 5 seconfds... Press Ctrl+C to stop early.")

    buffer = ""
    while datetime.now() < end_time:
        if ser.in_waiting:
            buffer += ser.read(ser.in_waiting).decode("utf-8", errors="ignore")

            # Process only complete lines
            while "\n" in buffer:
                line, buffer = buffer.split("\n", 1)
                line = line.strip().replace("\r", "")
                if not line or "GPS error" in line:
                    continue
                try:
                    lat, lon, time_str, hdop = line.split(",")
                    lat, lon, hdop = float(lat), float(lon), float(hdop)
                    time_val = datetime.strptime(time_str, "%H:%M:%S").time()

                    # skip duplicate timestamps
                    if data and data[-1]["time"] == time_val:
                        continue

                    data.append(
                        {
                            "latitude": lat,
                            "longitude": lon,
                            "time": time_val,
                            "hdop": hdop,
                        }
                    )
                except ValueError:
                    print(f"Malformed line: {line}")

        else:
            print("problems")  # small delay avoids busy-waiting

    print(f"Collected {len(data)} data points.")
    ser.close()

    df = pd.DataFrame(data)
    df.to_csv(destination, index=False)

    print(f"Data saved to {destination}")


def loadData(file_path):
    """
    Loads the recorded CSV file into a pandas DataFrame.
    Assumes the CSV has columns: latitude, longitude, time, hdop.
    """
    return pd.read_csv(file_path, parse_dates=["time"])


def getMercatorProjection(df):
    # Calulate mean latitude and longitude for projection center.
    # Can not be used close to 180th meridian or poles as angles wrap around.
    mean_lat = df["latitude"].mean()
    mean_lon = df["longitude"].mean()

    print(mean_lat, mean_lon)

    # Use a local UTM zone based on the mean position
    transformer = Transformer.from_crs(
        "epsg:4326",  # WGS84
        f"+proj=tmerc +lat_0={mean_lat} +lon_0={mean_lon} +k=1 +x_0=0 +y_0=0 +datum=WGS84",
        always_xy=True,
    )
    x, y = transformer.transform(df["longitude"].values, df["latitude"].values)

    df["x"] = x
    df["y"] = y

    df["real_x"], df["real_y"] = transformer.transform(9.235748, 39.226604)

    return df


def plotPrecision(df):
    # Reference = mean position
    mean_x = df["x"].mean()
    mean_y = df["y"].mean()

    x_real = df["real_x"].iloc[0]
    y_real = df["real_y"].iloc[0]

    std_x = df["x"].std()
    std_y = df["y"].std()
    drms = np.sqrt(std_x**2 + std_y**2)  # DRMS = 2D RMS error

    # Distance of each point from reference (in meters)
    df["error_m"] = np.sqrt((df["x"] - x_real) ** 2 + (df["y"] - y_real) ** 2)

    # CEP50 = median error
    cep50 = np.percentile(df["error_m"], 50)
    cep95 = np.percentile(df["error_m"], 95)

    # --- Plot ---
    fig, ax = plt.subplots(figsize=(6, 6))

    # Scatter plot of points
    ax.scatter(df["x"], df["y"], s=10, alpha=0.6, label="GPS points")

    # Plot center point
    ax.scatter(mean_x, mean_y, c="red", marker="x", s=100, label="Mean position")
    ax.scatter(x_real, y_real, c="blue", marker="x", s=100, label="Ground truth")

    # Draw radial circles (1, 2, 5, 10 m)
    for r in [1, 2, 5, 10]:
        circle = plt.Circle(
            (x_real, y_real), r, color="gray", fill=False, linestyle="--", alpha=0.7
        )
        ax.add_artist(circle)
        ax.text(mean_x + r, mean_y, f"{r} m", fontsize=8, va="bottom", ha="left")

    # Labels for CEP50 and CEP95
    ax.text(
        0.02,
        0.98,
        f"CEP50 = {cep50:.2f} m\nCEP95 = {cep95:.2f} m",
        transform=ax.transAxes,
        fontsize=10,
        verticalalignment="top",
        bbox=dict(boxstyle="round,pad=0.3", fc="white", alpha=0.7),
    )

    # Equal aspect ratio (so circles look round)
    ax.set_aspect("equal", "box")

    # ax.set_xlim(mean_x - 3, mean_x + 3)
    # ax.set_ylim(mean_y - 3, mean_y + 3)

    ax.set_xlabel("X (m)")
    ax.set_ylabel("Y (m)")
    ax.set_title("GPS Precision Plot")
    ax.legend()

    plt.show()


def checksumCalculator(message):
    """
    Compute UBX checksum (Fletcher-8) for given message bytes.
    Expects input as Class+ID+Length+Payload (no sync bytes).
    Returns (CK_A, CK_B).
    """
    ck_a, ck_b = 0, 0
    for b in message:
        ck_a = (ck_a + b) & 0xFF
        ck_b = (ck_b + ck_a) & 0xFF

    print(f"Checksum: {ck_a:02X} {ck_b:02X}")
    return ck_a, ck_b
