def bit_stuff(data):
    stuffed = ""
    count = 0

    for bit in data:
        stuffed += bit

        if bit == '1':
            count += 1
            if count == 5:
                stuffed += '0'
                count = 0
        else:
            count = 0

    return stuffed


def bit_destuff(data):
    destuffed = ""
    count = 0
    i = 0

    while i < len(data):
        destuffed += data[i]

        if data[i] == '1':
            count += 1

            if count == 5:
                i += 1       # Remove stuffed 0
                count = 0
        else:
            count = 0

        i += 1

    return destuffed


# Sender
sender_data = input("Enter sender data: ")

stuffed_data = bit_stuff(sender_data)

print("\n--- Sender Side ---")
print("Original data :", sender_data)
print("Stuffed data  :", stuffed_data)

# Data sent through the network
received_data = stuffed_data

# Receiver
destuffed_data = bit_destuff(received_data)

print("\n--- Receiver Side ---")
print("Received data :", received_data)
print("Destuffed data:", destuffed_data)