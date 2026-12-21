import {Card} from "./card.jsx"
import Data from "../src/assets/data.jsx"

// const nums = [1,2,3,4]

// const squared = nums.map((x)=>x*x)
// console.log(squared)
// const names = ["hello","cat","boy"]
// const namescapital = names.map(function(element,index){
//     return element.charAt(0).toUpperCase() + element.slice(1);
// });
// console.log(namescapital)
// const pokemon = ["pikachu","charmander"]
// const newPokemon = pokemon.map(function(element,index){
//     return  "<p>" + element + "</>" 
// })
// console.log(newPokemon)
let cnt=0
const Rendering = Data.map(function(card,index){
    return (
        <Card key = {cnt++} name = {card.name} email = {card.email} phone = {card.phone} />
    )
})

function App(){
    return (
        <div>
            {Rendering}
        </div>
    )
}

export {App};

