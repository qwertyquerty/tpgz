#include "fs.h"
#include "font.h"
#include <dvd.h>
#include "m_Do/m_Do_printf.h"
#include "fifo_queue.h"
#include <cstring>

#define MAX_READ_SIZE 2400

void loadFile(const char* filePath, void* buffer, signed long length, signed long offset) {
    if (length <= 0 || length > MAX_READ_SIZE) {
        OSReport("invalid file size\n");
        FIFOQueue::push("invalid file size", Queue);
        return;
    }
    DVDFileInfo fileInfo;
    if (DVDOpen(filePath, &fileInfo)) {
        unsigned char middleman[MAX_READ_SIZE] __attribute__((aligned(32)));
        const signed long paddedLength = ((length + 31) / 32) * 32; // round up to nearest 32
        int bytesRead = DVDReadPrio(&fileInfo, middleman, paddedLength, offset, 2);
        DVDClose(&fileInfo);
        if (bytesRead == 0) {
            OSReport("no bytes read!\n");
            FIFOQueue::push("no bytes read!", Queue);
        } else if (bytesRead != paddedLength) {
            OSReport("read %d bytes, expected %ld bytes\n", bytesRead, paddedLength);
            FIFOQueue::push("read diff amt bytes than expected!", Queue);
        } else {
            std::memcpy(buffer, middleman, length);
        }
    } else {
        OSReport("failed to open file %s\n", filePath);
        FIFOQueue::push("failed to open file!", Queue);
    }
}
