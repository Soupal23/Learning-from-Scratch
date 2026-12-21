import { createRoot } from "react-dom/client"
import RealHeader from "../components/header.jsx"
import {App} from "../components/app.jsx"
const mainDomElement = document.getElementById("root")

const mainRoot = createRoot(mainDomElement) 

function Second(){
    return (
        <div>
            <h1>hello chicken biiyani</h1>
            <p>lets eat ymm</p>
        </div>
    )
}

function MainContent(){
    return(
        <div>
            <Second/>
            <h1>Hello sigmas</h1>
            <ul>
                <li>pour water</li>
                <li>pour tea leaves</li>
                <li>heat them</li>
            </ul>
        </div>
    )
}

mainRoot.render(
    <div>
        <RealHeader/>
        <MainContent/>
        <h1>Get ready sigmas</h1>
        <App/>
    </div>
)