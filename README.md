# g2l-thing-ot-ui
User interface for a OpenThread network

## Compile and run
Inside a zephyr environment:
```
west build -b promicro_nrf52840/nrf52840/uf2
west flash
```

## Tasks
- [ ] WS2812 support for led strips
- [ ] Generic button capability to send triggers to CoAP server
- [ ] CoAP client to fetch data from a relevant CoAP server
- [ ] Basic screen with data, time and weather info

## Copyright
2025 G2Labs Grzegorz Grzęda under MIT license