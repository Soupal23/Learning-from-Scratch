import Head from "./header.jsx"
import Inputbar from "./inputbar.jsx"
import { Sendbar } from "./sendbar.jsx"
import ComponentList from "./componenetlist.jsx"
function App(){
    return (
        <div>
            <Head/>
            <Inputbar/>
            <ComponentList/>
            <Sendbar/>
        </div>
    )
}

export default App