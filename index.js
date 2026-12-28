import { SerialPort } from 'serialport'
import { ReadlineParser } from '@serialport/parser-readline'

const port = new SerialPort({ path: 'COM3', baudRate: 9600 })
const parser = port.pipe(new ReadlineParser({ delimiter: '\n' }))
let lastIsLeave

parser.on('data', (data) => {
  const distance = Number(data.trim())
  console.log(distance)

  const isLeave = distance > 980
  if (isLeave === lastIsLeave) return
  lastIsLeave = isLeave

  if (isLeave) {
    sendCommand('9_Off')
    sendCommand('11_On')
  } else {
    sendCommand('9_On')
    sendCommand('11_Off')
  }
})

function sendCommand(cmd) {
  port.write(`${cmd}\n`)
}
