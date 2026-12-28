import { SerialPort } from 'serialport'
import { ReadlineParser } from '@serialport/parser-readline'

const port = new SerialPort({ path: 'COM3', baudRate: 9600 })
const parser = port.pipe(new ReadlineParser({ delimiter: '\n' }))

// Receive
parser.on('data', (data) => {
  const message = data.trim()
  console.log(message)
})

// Send
function sendCommand(cmd) {
  port.write(`${cmd}\n`)
}

// After connection
port.on('open', () => {
  setTimeout(() => {
    sendCommand('9_On')
    sendCommand('10_On')
    sendCommand('11_On')
  }, 2000)

  setTimeout(() => {
    sendCommand('9_Off')
    sendCommand('10_Off')
    sendCommand('11_Off')
  }, 4000)
})
