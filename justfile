DEFAULT_PORT := "/dev/cu.usbserial-0001"

run port=DEFAULT_PORT:
    idf.py build
    idf.py -p {{port}} flash
    idf.py -p {{port}} monitor

monitor port=DEFAULT_PORT:
    idf.py -p {{port}} monitor
