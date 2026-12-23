### Chat Server
#### Requirements
1. Up to 10 clients can connect to server concurrently.
2. Up to 10 clients can send up to 100 text messages of maximum size 100 to the server concurrently.
3. Server should write the text messages in a file named message.txt.
4. Client can close the connection.

## Agreed Protocol

- Transport: TCP, listening on `127.0.0.1:8000` on all local interfaces.
- Framing: each message is NUL-terminated. The test client terminates its input with `0x00`.
- Limit: text size is 1-100 bytes, excluding the NUL terminator.
- Client limit: one receiver thread handles up to 100 valid messages per client.
- Connection limit: at most 10 receiver threads remain active; an 11th connection is closed immediately.
- Persistence: valid messages are appended, in receive order, to `message.txt`, one message followed by newline.
- Disconnection: EOF or a client socket close stops that receiver and releases its client slot.
- No broadcast behavior is included: the server persists received messages only.

## Build and Run

```bash
cd server
make
./server.out
```

In another terminal, send NUL-terminated input with the test client:

```bash
cd server
printf 'hello\0world\0' | ./test_client
```

Stop the server with `Ctrl+C` or `SIGTERM`.

See `../ASSUMPTIONS.md` for newly adopted assumptions.

<img width="433" height="117" alt="image" src="https://github.com/user-attachments/assets/183e41be-24d8-4183-9fec-d06984e8b8ad" />

-----

### Server Architecture
<img width="411" height="211" alt="image" src="https://github.com/user-attachments/assets/58ab5051-b008-442a-8176-787cafc2a98f" />

---
<!-- ### Client Architecture
<img width="334" height="209" alt="image" src="https://github.com/user-attachments/assets/d77ec642-3845-4284-86e4-750fb37a2ec8" /> -->

---
### Connection Manager and Receiver
<img width="506" height="298" alt="image" src="https://github.com/user-attachments/assets/b573aa5e-b033-4e52-a5f5-b60e184401d1" />

---
### Receivers and Writers
<img width="259" height="175" alt="image" src="https://github.com/user-attachments/assets/b2db9274-1b49-4fac-ab7d-68d2116902c6" />

---
<img width="497" height="77" alt="image" src="https://github.com/user-attachments/assets/333d5ff8-6108-4a3d-975b-a707141c5980" />

---
<img width="124" height="208" alt="image" src="https://github.com/user-attachments/assets/989c2099-68a3-4a01-88cb-0220ad7021d2" />

