# CRC is an error detection technique used to check whether data has been corrupted during transmission

# working of CRC
# suppose : data to send = 1101011011
#           generator(divisor) = 10011
# step 1 - append zeroes -> if length of generator is n, append n - 1 zeroes to data 
# step 2 - perform xor division of appended data with generator
#          algorithm to take xor division:
#          take first len(generator) bits in consideration
#          while there are more bits present :
#               if first bit is 1 :
#                   xor with generator
#               else :
#                   xor with all zeroes
# step 3 - the remainder of xor division of appended data and generator is CRC bits
# step 4 - form transmitted frame -> original data + CRC bits

def crc_division(appended_data, generator) :
    appended_data = list(appended_data)
    generator = list(generator)
    # perform xor division
    n = len(generator)
    for i in range(len(appended_data) - n + 1) :
        if data[i] == '1' :
            for j in range(n) :
               appended_data[i + j] = str(int(data[i + j]) ^ int(generator[j]))
    # last n-1 bits are the remainder
    return ''.join(data[-(n - 1):])
    
# sender
data = "1101011011"
generator = "100x11"

# append zeroes
appended_data = data + "0" * (len(generator) - 1)

crc_bits = crc_division(appended_data, generator)

print("Data : ",data)
print("Generator : ",generator)
print("Appended data : ",appended_data)
print("CRC : ",crc_bits)

# transmitted frame
transmitted_data = data + crc_bits

print("Transmitted data : ",transmitted_data)

# receiver
remainder = crc_division(transmitted_data, generator)
if int(remainder, 2) == 0 :
    print("no error")
else :
    print("error")