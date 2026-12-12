import os
import glob
from header import *

# This script generates the file mining_minigame.h on src/data folder
# based on the 4bpp graphics in graphics/mining_minigame/items and graphics/mining_minigame/stones folders

# Start of code

# Go to project's root
file_path = CheckPath(__file__)

xcoord_table = [
    0,2,4,6,
    0,2,4,6,
    0,2,4,6,
    0,2,4,6
]

ycoord_table = [
    0,0,0,0,
    2,2,2,2,
    4,4,4,4,
    6,6,6,6
]

analysed_sprite_data = []
item_strings = []

def Read4bppFile(file_path):
    data_32bit_chunks = []

    with open(file_path, 'rb') as file:
        # Read the entire file content
        byte_data = file.read()

        # Iterate over the data in 4-byte (32-bit) chunks
        for i in range(0, len(byte_data), 4):
            chunk = byte_data[i:i+4] # Combine up to 4 bytes into a 32-bit integer

            # Convert bytes to an integer (big-endian)
            chunk_value = int.from_bytes(chunk, byteorder='big')
            data_32bit_chunks.append(chunk_value)

    return data_32bit_chunks

def IsTileTransparent(tile, data):
    first_tile_starting_idx = (xcoord_table[tile] + ycoord_table[tile] * 8) * 8
    second_tile_starting_idx = (xcoord_table[tile] + (ycoord_table[tile] + 1) * 8) * 8

    for row in range(first_tile_starting_idx, first_tile_starting_idx + 16):
        if data[row] > 0:
            return 1

    for row in range(second_tile_starting_idx, second_tile_starting_idx + 16):
        if data[row] > 0:
            return 1

    return 0

def GetItemEnumByName(name):
    result = 'MININGID'

    for part in name.split('_'):
        result += f'_{part.upper()}'
    
    return result

def TurnAnalysedDataIntoString(data, name):
    result = '        '
    isTileToDigUp = 'FALSE'

    for i in data:
        if i == 1:
            isTileToDigUp = 'TRUE'
        elif i == 0:
            isTileToDigUp = 'FALSE'

        result = f'{result}{isTileToDigUp}, '

    result = result[:-1]
    result = '    [' + GetItemEnumByName(name) + '] = {\n' + result + '\n    },\n'

    item_strings.append(result)

for path in glob.glob(f'{file_path}/graphics/mining_minigame/items/*.4bpp'):
    data = Read4bppFile(path)

    if data:
        for tile in range(0, 16):
            analysed_sprite_data.append(IsTileTransparent(tile, data))
        
        TurnAnalysedDataIntoString(analysed_sprite_data, os.path.basename(path.removesuffix('.4bpp')))
        analysed_sprite_data = []

for path in glob.glob(f'{file_path}/graphics/mining_minigame/stones/*.4bpp'):
    data = Read4bppFile(path)

    if data:
        for tile in range(0, 16):
            analysed_sprite_data.append(IsTileTransparent(tile, data))
        
        TurnAnalysedDataIntoString(analysed_sprite_data, os.path.basename(path.removesuffix('.4bpp')))
        analysed_sprite_data = []

# Write to mining_minigame.h
file = open(f'{file_path}/src/data/mining_minigame.h', 'w')
file.write(f'// {GetDontModifyHeader(__file__)}\n\n')
file.write('static const bool8 sSpriteTileTable[][16] =\n{\n')
file.writelines(item_strings)
file.write('};\n')
file.close()

print('End!')