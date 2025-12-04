[org 0x1000]

start:
    ; --- 1. SETUP GRAPHICS MODE ---
    mov ah, 0x00
    mov al, 0x13    ; Mode 13h (320x200, 256 colors)
    int 0x10

    ; --- 2. INITIALIZE STATE ---
    ; We will use CX for X position, DX for Y position
    mov cx, 160     ; Start in middle of screen (X=160)
    mov dx, 100     ; Start in middle of screen (Y=100)

game_loop:
    ; --- 3. DRAW PIXEL ---
    ; BIOS Interrupt 0x10, Command 0x0C (Write Graphics Pixel)
    mov ah, 0x0C    
    mov al, 0x0F    ; Color 0x0F = White
    int 0x10        ; Draw the pixel at (CX, DX)

    ; --- 4. WAIT FOR INPUT ---
    ; BIOS Interrupt 0x16, Command 0x00 (Read Key Press)
    ; This freezes the CPU until a key is pressed.
    mov ah, 0x00
    int 0x16
    
    ; The "Scan Code" (physical key ID) is returned in AH.
    ; The "ASCII Character" is returned in AL.
    ; Arrow keys don't have ASCII, so we check Scan Codes (AH).

    ; --- 5. HANDLE MOVEMENT ---
    cmp ah, 0x48    ; Up Arrow
    je move_up
    cmp ah, 0x50    ; Down Arrow
    je move_down
    cmp ah, 0x4B    ; Left Arrow
    je move_left
    cmp ah, 0x4D    ; Right Arrow
    je move_right

    jmp game_loop   ; If it was some other key, ignore and loop

move_up:
    dec dx          ; Decrease Y
    jmp game_loop

move_down:
    inc dx          ; Increase Y
    jmp game_loop

move_left:
    dec cx          ; Decrease X
    jmp game_loop

move_right:
    inc cx          ; Increase X
    jmp game_loop