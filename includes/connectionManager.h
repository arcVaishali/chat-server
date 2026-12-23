int GetAddressInfo(void);
int Socket(void);
int Bind(int sock_fd);
int Listen(int sock_fd);
int Accept(int sock_fd);
int Close(int sock_fd);
void FreeAddressInfo(void);