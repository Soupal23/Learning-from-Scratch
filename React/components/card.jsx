function Card({name,email,phone}){
    return (
        <div>
            <h3>Name:</h3>
            <p>{name}</p>
            <h3>Contact information:</h3>
            <p>Email: {email}</p>
            <p>Phone Number: {phone}</p>
        </div>
    )
}

export {Card};